"""Independent local-agent search sessions and a persistent candidate database."""
from concurrent.futures import ThreadPoolExecutor, as_completed
from importlib.metadata import version
from pathlib import Path

from .driver import run_loop, save_json
from .evaluation import AnalyticalCostModel, NumericalEvaluator
from .ir_utils import analyze_file
from .regions import partition_model


def run_stage1(baseline, agent_factory, registry, output_dir, region_count=None,
               branches=2, max_steps=4, workers=2, reference=None,
               numerical_validation="auto", constraints=None, assumed_lanes=1, *,
               max_region_work=None):
    if min(branches, max_steps, workers, assumed_lanes) < 1:
        raise ValueError("Search counts and assumed_lanes must be positive")
    if numerical_validation not in ("auto", "iree", "off"):
        raise ValueError("numerical_validation must be auto, iree, or off")
    out = Path(output_dir).resolve()
    out.mkdir(parents=True, exist_ok=True)
    if (out / "stage1").exists():
        raise ValueError("Stage 1 already exists; choose a new output directory")
    work = out / "stage1"
    work.mkdir()
    baseline = Path(baseline).resolve()
    baseline_graph = analyze_file(baseline)
    save_json(work / "source_graph.json", baseline_graph)
    partitioned = work / "baseline.mlir"
    partition = partition_model(baseline, partitioned, region_count, max_region_work=max_region_work)
    save_json(work / "regions.json", partition)
    graph = analyze_file(partitioned)
    symbols = {r["symbol"]: r["region_id"] for r in partition["regions"]}
    calls = {o["id"]: o for o in graph["operations"] if o["name"] == "func.call"}
    for region in partition["regions"]:
        call = next(o for o in calls.values() if o["callee"] == region["symbol"])
        region["producer_regions"] = sorted({symbols[calls[p]["callee"]] for p in call["producers"]
                                             if p in calls and calls[p]["callee"] in symbols})
    save_json(work / "regions.json", partition)
    save_json(work / "graph.json", graph)
    save_json(work / "pass_registry.json", registry.describe())
    reference = Path(reference).resolve() if reference else None
    if numerical_validation == "iree" and reference is None:
        raise ValueError("IREE validation requires a PyTorch reference.pt; pass --reference with --input-mlir")
    evaluator = NumericalEvaluator(reference) if reference and numerical_validation != "off" else None
    numerical = evaluator.evaluate(partitioned, work / "baseline_validation") if evaluator else {"status": "not_performed"}
    if evaluator and numerical["status"] != "passed":
        save_json(work / "failure.json", {"stage": "partitioned_baseline_numerical_validation", "result": numerical})
        raise RuntimeError("Partitioned baseline failed numerical validation; see stage1/baseline_validation")
    model = AnalyticalCostModel(assumed_lanes)
    config = {"regions_requested": region_count, "regions_discovered": len(partition["regions"]),
              "partition_method": partition["method"],
              "max_region_work": max_region_work,
              "branches_per_region": branches, "max_steps_per_branch": max_steps,
              "workers": workers, "numerical_validation": numerical_validation,
              "reference": str(reference) if reference else None,
              "assumed_lanes": assumed_lanes, "constraints": constraints or {},
              "versions": {name: version(name) for name in ("torch", "torch-mlir", "iree-base-compiler", "iree-base-runtime")}}
    save_json(work / "config.json", config)

    def explore(region):
        rid = region["region_id"]
        folder = work / "agents" / rid
        folder.mkdir(parents=True)
        records = [{"region_id": rid, "candidate_id": rid + "_baseline",
                    "parent_candidate_id": None, "transformations": [],
                    "valid": True, "mlir_verified": True,
                    "eligible_for_selection": numerical["status"] == "passed",
                    "numerical_validation": numerical, "interface": region["interface"],
                    "mlir_path": str(partitioned), "sha256": graph["sha256"],
                    "cost": model.estimate(graph, rid, [])}]
        seen = {graph["sha256"]}
        sessions = []
        for branch in range(branches):
            agent = agent_factory(rid, branch)
            context = {"agent_id": rid, "branch_index": branch,
                       "region_interface": region["interface"], "producer_regions": region["producer_regions"],
                       "objective": "Generate distinct correct candidates; use compiler, numerical and analytical feedback",
                       "prior_candidates": [{"candidate_id": r["candidate_id"], "transformations": r["transformations"],
                                             "cost": r["cost"]} for r in records]}
            print(f"[Stage 1] {rid} branch {branch + 1}/{branches}: {agent.kind}", flush=True)
            branch_dir = folder / f"branch_{branch:03d}"
            result = run_loop(partitioned, agent, registry, branch_dir, max_steps,
                              constraints, rid, evaluator, context, model)
            sessions.append({"branch": branch, "agent_kind": agent.kind,
                             "termination": result["termination"], "failed": result["failed"],
                             "applied": result["applied"]})
            actions = []
            parent_id = records[0]["candidate_id"]
            for step in result["history"]:
                if step["status"] != "applied":
                    continue
                actions.append(step["action"])
                sha = step["candidate_sha256"]
                if sha in seen:
                    parent_id = next(r["candidate_id"] for r in records if r["sha256"] == sha)
                    continue
                seen.add(sha)
                candidate_id = f"{rid}_b{branch:03d}_s{step['step']:03d}"
                validation = step["numerical_validation"]
                records.append({"region_id": rid, "candidate_id": candidate_id,
                    "parent_candidate_id": parent_id, "transformations": list(actions),
                    "valid": True, "mlir_verified": True,
                    "eligible_for_selection": validation["status"] == "passed",
                    "numerical_validation": validation, "interface": region["interface"],
                    "mlir_path": str(branch_dir / "steps" / f"{step['step']:03d}" / "output.mlir"),
                    "sha256": sha, "cost": step["cost"]})
                parent_id = candidate_id
            save_json(folder / "candidates.json", records)
        local = {"region_id": rid, "sessions": sessions, "candidate_count": len(records),
                 "status": "explored" if len(records) > 1 else "baseline_only"}
        save_json(folder / "report.json", local)
        return records, local

    all_records, reports = [], []
    with ThreadPoolExecutor(max_workers=workers) as executor:
        pending = {executor.submit(explore, region): region for region in partition["regions"]}
        for future in as_completed(pending):
            records, report = future.result()
            all_records.extend(records)
            reports.append(report)
            save_json(work / "candidates.json", sorted(all_records, key=lambda r: r["candidate_id"]))
    reports.sort(key=lambda r: r["region_id"])
    all_records.sort(key=lambda r: r["candidate_id"])
    report = {"stage": 1, "regions": len(reports), "local_agent_tasks": len(reports),
              "agent_sessions": len(reports) * branches,
              "agent_kinds": sorted({s["agent_kind"] for r in reports for s in r["sessions"]}),
              "candidate_count": len(all_records),
              "transformed_candidates": sum(bool(r["transformations"]) for r in all_records),
              "numerically_checked_candidates": sum(r["eligible_for_selection"] for r in all_records),
              "failed_attempts": sum(s["failed"] for r in reports for s in r["sessions"]),
              "baseline_validation": numerical, "region_reports": reports,
              "candidate_database": str(work / "candidates.json"),
              "global_selection": "not_implemented", "performance": "analytical_estimates_only"}
    save_json(work / "report.json", report)
    return report
