"""Regional strategy sets, ILP assembly, fusion and inter-function storage search."""

import hashlib
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import torch
from torch_mlir import ir

from .agents import make_agent
from .assembly import assemble, fuse, proposals
from .directives import validate
from .driver import save_json
from .evaluation import NumericalEvaluator
from .hls import check_cpp, generate
from .ir_utils import analyze_text, context, digest
from .passes import default_registry
from .regions import validate_scope
from .synthesis import fits, read_report, select, synthesize

LOCAL = """Choose a JOINT MLIR strategy for this region on U55C, 5 ns. Minimize
worst case cycles. You may optimize MANY operations in a single region. Each
proposal starts from original MLIR. Return only JSON {"ops":[...]} or {"ops":[]}
if no useful target. Use unique numeric IDs from the input. For a matmul use
{"id":N,"tile":[m,n,0],"interchange":true,"unroll":8,"ii":1,"partition":8}.
m,n positive divisors of M,N, m<M and n<N. Interchange=true schedules independent
columns inside K (strongly preferred for pipelining), false keeps the reduction
inside, requiring unroll=1. Unroll and cyclic partition are in [1,2,4,8], 1 bank
means automatic. Unroll must divide n. II in [1,2,4]. Optimize ALL eligible dense
matmuls when present, not just the first. Wide column tiles amortize pipeline
drain. Try a distinct strategy in the second trial using the first HLS result.
For generic ops use {"id":N,"order":[...],"tile":[...]}: optional permutation
of parallel axes only, then optional tile sizes in permuted order. Use 0 for
untiled axes and reductions, positive divisors smaller than extents otherwise.
Generic rewrites may combine interchange and tiling. Prefer parallel elementwise
ops over reductions. No raw code, no other fields."""


def load(p):
    return json.loads(p.read_text())


def operations(text):
    groups = {f"region_{i:03d}": [] for i in range(8)}
    for i, op in enumerate(analyze_text(text)["operations"]):
        if (
            op.get("region_id")
            and op["name"] in ("linalg.matmul", "linalg.generic")
            and op.get("loop_kinds")
        ):
            groups[op["region_id"]].append(
                dict(
                    id=i,
                    path=op["id"],
                    kind=op["name"][7:],
                    shape=op["loop_extents"],
                    iterators="".join(k[0] for k in op["loop_kinds"]),
                )
            )
    return groups


def decide(folder, prompt, state, model=None, key=None, replay=None, provider=None):
    folder.mkdir(parents=True, exist_ok=True)
    save_json(folder / "request.json", dict(prompt=prompt, state=state))
    if replay:
        result = load(replay / folder.name / "response.json")
    elif (folder / "response.json").exists():
        return load(folder / "response.json")
    else:
        agent = make_agent(provider, model, api_key=key, timeout=180, effort="high")
        result = agent.decide(state, prompt)
        save_json(folder / "metadata.json", agent.last_metadata)
    save_json(folder / "response.json", result)
    print(folder.name, result, flush=True)
    return result


def ask_local(root, rid, ops, metrics, history, **kwargs):
    return decide(
        root / f"{rid}_trial{len(history)}",
        LOCAL,
        dict(
            region=rid,
            operations=[{k: v for k, v in op.items() if k != "path"} for op in ops],
            baseline=metrics,
            previous=history,
        ),
        **kwargs,
    )


def transform(source, folder, rid, ops, proposal):
    from .directives import annotate

    index = {op["id"]: op for op in ops}
    edits = proposal["ops"]
    if not edits or len({e["id"] for e in edits}) != len(edits):
        raise ValueError("Missing or repeated operation")
    path = source
    plans = []
    changes = []
    # Reverse program order keeps the earlier operation paths stable.
    for e in sorted(edits, key=lambda e: e["id"], reverse=True):
        op = index[e["id"]]
        shape = op["shape"]
        kinds = op["iterators"]
        actions = []
        if op["kind"] == "matmul":
            if (
                set(e) != {"id", "tile", "interchange", "unroll", "ii", "partition"}
                or type(e["interchange"]) != bool
            ):
                raise ValueError("Expected a complete matrix strategy")
            m, n, k = e["tile"]
            if not (0 < m < shape[0] and 0 < n < shape[1] and k == 0):
                raise ValueError("Require true row and column tiling")
            if not e["interchange"] and e["unroll"] != 1:
                raise ValueError("Cannot unroll reduction")
            plan = {k: e[k] for k in ("unroll", "ii", "partition")}
            validate(plan, n)
            plans.insert(0, plan)
            changes.insert(0, e["interchange"])
        elif set(e) - {"id", "order", "tile"}:
            raise ValueError("Invalid generic parameters")
        if "order" in e:
            order = e["order"]
            if sorted(order) != list(range(len(shape))) or any(
                k == "r" and order[i] != i for i, k in enumerate(kinds)
            ):
                raise ValueError("Invalid loop permutation")
            shape = [shape[i] for i in order]
            actions.append(("interchange", dict(order=order)))
        if "tile" in e:
            for t, s, k in zip(e["tile"], shape, kinds, strict=True):
                if type(t) != int or t < 0 or (t and (k == "r" or s % t)):
                    raise ValueError("Invalid tile vector")
            actions.append(("tile", dict(sizes=e["tile"])))
        if not actions:
            raise ValueError("No action")
        for action, options in actions:
            command = {"pass": action, "target": op["path"], "options": options}
            default_registry().validate(command, analyze_text(path.read_text()))
            out = folder / f"{e['id']}_{action}.mlir"
            save_json(out.with_suffix(".json"), command)
            subprocess.run(
                [
                    sys.executable,
                    "-m",
                    "mlir_agent.worker",
                    str(path),
                    str(out),
                    str(out.with_suffix(".json")),
                ],
                capture_output=True,
                check=True,
                timeout=90,
            )
            path = out
    final = folder / "design.mlir"
    if plans:
        annotate(path, final, plans, changes)
    else:
        final.write_text(path.read_text())
    validate_scope(source.read_text(), final.read_text(), rid)
    return final


def evaluate_hls(path, folder, top, cases, emitter, reuse, on_chip=None):
    cached = isinstance(emitter, Path) and emitter.is_dir()
    helpers = emitter / folder.name if cached else emitter
    generate(path, folder, helpers, on_chip=on_chip)
    errors = check_cpp(folder, cases)
    if reuse is None:
        xml = helpers / (top + "_csynth.xml")
        expected = load(helpers / "hashes.json")
        for f in (folder / "design.cpp", xml):
            if hashlib.sha256(f.read_bytes()).hexdigest() != expected[f.name]:
                raise RuntimeError(
                    f"Archived input mismatch for {folder.name}/{f.name}"
                )
        result = read_report(xml)
    else:
        result = synthesize(folder, top, reuse=reuse)
    result["cpp_max_abs"] = max(errors)
    print(folder.name, result["cycles"], result["resources"], flush=True)
    return result


def measure(path, folder, top, ref, cases, emitter, reuse):
    verdict = NumericalEvaluator(ref).evaluate(path, folder)
    if verdict["status"] != "passed":
        raise ValueError("IREE validation failed")
    return evaluate_hls(path, folder, top, cases, emitter, reuse)


def regional(source, root, workers, emitter, reuse, **agent):
    ref = source / "reference.pt"
    cases = torch.load(ref, weights_only=True, map_location="cpu")["cases"]
    original = source / "stage1/baseline.mlir"
    groups = operations(original.read_text())

    def evaluate(rid):
        records = []
        history = []
        for trial in (-1, 0, 1):
            if trial == -1:
                name = rid + "_baseline"
                folder = root / name
                folder.mkdir(exist_ok=True)
                path = folder / "design.mlir"
                path.write_text(original.read_text())
                proposal = {"ops": []}
            else:
                proposal = ask_local(
                    root, rid, groups[rid], records[0]["metrics"], history, **agent
                )
                name = rid + f"_trial{trial}"
                folder = root / name
                if not proposal.get("ops"):
                    break
            try:
                if trial != -1:
                    path = transform(original, folder, rid, groups[rid], proposal)
                sha = digest(path.read_text())
                if any(sha == r["sha256"] for r in records):
                    raise ValueError("Duplicate MLIR strategy")
                metrics = measure(
                    path, folder, "agent_" + rid, ref, cases, emitter, reuse
                )
                record = dict(
                    region_id=rid,
                    candidate_id=name,
                    mlir_path=str(path.resolve()),
                    sha256=sha,
                    eligible_for_selection=True,
                    valid=True,
                    mlir_verified=True,
                    numerical_validation={"status": "passed"},
                    transformations=proposal["ops"],
                    metrics=metrics,
                )
                records.append(record)
                save_json(folder / "record.json", record)
                if trial != -1:
                    history.append(dict(plan=proposal, metrics=metrics))
            except (
                ValueError,
                KeyError,
                TypeError,
                AssertionError,
                subprocess.SubprocessError,
            ) as ex:
                if trial == -1:
                    raise
                msg = str(ex)[:240]
                print("REJECTED", name, msg, flush=True)
                history.append(dict(plan=proposal, error=msg))
            save_json(root / (rid + ".json"), history)
        return records

    with ThreadPoolExecutor(workers) as pool:
        records = [r for group in pool.map(evaluate, reversed(groups)) for r in group]
    save_json(root / "candidates.json", records)
    return records


FUSION = """You control function fusion for a sequential MLIR encoder on U55C.
Choose the next change that minimizes worst-case cycles while meeting 5 ns and
the device capacities. Review the current program, regional estimates, measured
whole-encoder metrics and earlier trials. Each legal pair names two consecutive
calls with a data dependency. Static saved bytes are an estimate, not a ranking
or measured time. Return JSON {"pair":["exact_producer","exact_consumer"]} from
the menu, or {"stop":true} if further fusion is not worthwhile. No other fields."""


def choose_pair(response, menu):
    if response == {"stop": True}:
        return None
    for item in menu:
        if response == {"pair": item["pair"]}:
            return item
    raise ValueError("Fusion agent must choose a listed dependency or stop")


def compose(source, root, records, emitter, reuse, workers=4, **agent):
    """Select regional sets, then request up to three measured fusion decisions."""
    baseline = (source / "stage1/baseline.mlir").read_text()
    ref = source / "reference.pt"
    cases = torch.load(ref, weights_only=True, map_location="cpu")["cases"]
    budget = records[0]["metrics"]["capacity"]
    feasible = [r for r in records if fits(r["metrics"], budget, 5)]
    chosen = select(feasible, budget)
    report = dict(
        selection=sorted(r["candidate_id"] for r in chosen),
        budget=budget,
        predicted=sum(r["metrics"]["cycles"] for r in chosen),
        pairs=[],
        designs={},
    )
    designs = {"baseline": baseline, "selected": assemble(baseline, chosen)}

    def evaluate(name):
        folder = root / name
        folder.mkdir()
        path = folder / "design.mlir"
        path.write_text(designs[name])
        return name, measure(path, folder, "encoder", ref, cases, emitter, reuse)

    with ThreadPoolExecutor(workers) as pool:
        report["designs"] = dict(pool.map(evaluate, designs))
    metrics = report["designs"]
    incumbent = min(
        (n for n, m in metrics.items() if fits(m, budget, 5)),
        key=lambda n: metrics[n]["cycles"],
    )
    report["fusion_trials"] = []
    report["fusion_stop"] = "budget"
    for step in range(1, 4):
        text = designs[incumbent]
        tried = [t["pair"] for t in report["fusion_trials"] if t["parent"] == incumbent]
        menu = sorted(
            (p for p in proposals(text) if p["pair"] not in tried),
            key=lambda p: p["pair"],
        )
        if not menu:
            report["fusion_stop"] = "no legal pairs"
            break
        state = dict(
            current=incumbent,
            designs=metrics,
            remaining=4 - step,
            choices=menu,
            regional_cycles={r["region_id"]: r["metrics"]["cycles"] for r in chosen},
            history=report["fusion_trials"],
        )
        answer = decide(root / f"fusion_agent_{step}", FUSION, state, **agent)
        pair = choose_pair(answer, menu)
        if pair is None:
            report["fusion_stop"] = "agent"
            break
        name = f"fusion_{step}"
        designs[name] = fuse(text, pair["pair"])
        _, result = evaluate(name)
        metrics[name] = result
        accepted = (
            fits(result, budget, 5) and result["cycles"] < metrics[incumbent]["cycles"]
        )
        report["fusion_trials"].append(
            dict(**pair, parent=incumbent, name=name, accepted=accepted)
        )
        if accepted:
            report["pairs"].append(pair)
            incumbent = name
    report["best"] = incumbent
    save_json(root / "assembly.json", report)
    return report


GLOBAL = """You control how the remaining MLIR functions exchange data on U55C.
Minimize whole-design cycles at 5 ns within capacities, with LUT as a tie breaker.
Each buffer is shared between the listed function calls. Choose the IDs to put on
chip and choose their implementations. Omit IDs to keep them on external AXI scratch.
auto means a local array inferred by Vitis, bram and uram request explicit dual-port
memories. Choose one or two new alternatives per round. JSON only:
{"plans":[{"auto":[1],"bram":[2],"uram":[]}]}. Include all three fields. Use only
valid buffer IDs; placements within each plan must be disjoint. Each proposal starts
from the same post-fusion program. Consider prior results and do not repeat plans.
You may instead output {"stop":true} when further exploration isn't useful."""


def refine(source, root, report, emitter, reuse, workers=2, **agent):
    from .boundaries import boundary_buffers, validate_storage

    current = report["best"]
    design = root / current
    with context():
        module = ir.Module.parse((design / "loops.mlir").read_text())
        buffers = [meta for _, meta in boundary_buffers(module)]
    ref = source / "reference.pt"
    cases = torch.load(ref, weights_only=True, map_location="cpu")["cases"]
    report.update(
        buffers=buffers,
        before_storage=current,
        storage=[],
        storage_stop="budget" if buffers else "no shared buffers",
    )
    seen = set()

    def evaluate(item):
        i, plan = item
        name = f"storage_{i}"
        folder = root / name
        folder.mkdir()
        path = folder / "design.mlir"
        path.write_text((design / "design.mlir").read_text())
        return name, evaluate_hls(path, folder, "encoder", cases, emitter, reuse, plan)

    for step in range(2 if buffers else 0):
        state = dict(
            buffers=buffers,
            current=current,
            designs=report["designs"],
            fusion_history=report["fusion_trials"],
            capacity=report["budget"],
            previous={f"storage_{i}": p for i, p in enumerate(report["storage"])},
        )
        response = decide(root / f"storage_agent_{step + 1}", GLOBAL, state, **agent)
        if response == {"stop": True}:
            report["storage_stop"] = "agent"
            break
        plans = response["plans"]
        if not isinstance(plans, list) or not 1 <= len(plans) <= 2:
            raise ValueError("Expected one or two storage plans")
        for plan in plans:
            signature = validate_storage(plan, buffers)
            if signature in seen:
                raise ValueError("Agent repeated a placement")
            seen.add(signature)
        offset = len(report["storage"])
        report["storage"].extend(plans)
        with ThreadPoolExecutor(workers) as pool:
            report["designs"].update(pool.map(evaluate, enumerate(plans, offset)))
        save_json(root / "storage_progress.json", report)
    return finalize(root, report, **agent)


def finalize(root, report, **agent):
    """Give the global agent the last word among measured, feasible designs."""
    valid = {k: m for k, m in report["designs"].items() if fits(m, report["budget"], 5)}
    state = dict(
        feasible=valid,
        fusion_trials=report["fusion_trials"],
        storage_parent=report["before_storage"],
        placements=report["storage"],
    )
    answer = decide(
        root / "final_agent",
        'Choose the deployment design from the measured feasible names. Minimize whole-encoder worst-case cycles; only on ties prefer lower LUTs. Storage plans are alternatives to keeping the storage_parent unchanged. Return JSON {"design":"exact name"}.',
        state,
        **agent,
    )
    if not isinstance(answer.get("design"), str) or answer["design"] not in valid:
        raise ValueError("Agent choice must be a measured feasible design")
    report["best"] = answer["design"]
    save_json(root / "report.json", report)
    print("Agent selected", report["best"], flush=True)
    return report
