"""Verify regional and whole-encoder measurements with the Python standard library."""

import hashlib
import itertools
import json
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "results/joint"


def load(name):
    return json.loads((ROOT / name).read_text())


def check(name, record, top="encoder"):
    xml = ROOT / name / (top + "_csynth.xml")
    if (
        hashlib.sha256(xml.read_bytes()).hexdigest()
        != load(name + "/hashes.json")[xml.name]
    ):
        raise ValueError("XML checksum mismatch: " + name)
    doc = ET.parse(xml)
    cfg = doc.find("UserAssignments")
    perf = doc.find("PerformanceEstimates")
    if (
        cfg.findtext("TopModelName") != top
        or cfg.findtext("Part") != "xcu55c-fsvh2892-2L-e"
        or float(cfg.findtext("TargetClockPeriod")) != 5
        or int(perf.findtext("SummaryOfOverallLatency/Worst-caseLatency"))
        != record["cycles"]
        or float(perf.findtext("SummaryOfTimingAnalysis/EstimatedClockPeriod"))
        != record["period_ns"]
    ):
        raise ValueError("Timing or target mismatch: " + name)
    for key in ("DSP", "BRAM_18K", "FF", "LUT", "URAM"):
        if any(
            int(doc.findtext("AreaEstimates/" + section + "/" + key))
            != record[field][key]
            for field, section in [
                ("resources", "Resources"),
                ("capacity", "AvailableResources"),
            ]
        ):
            raise ValueError("Resource mismatch: " + name)


def main():
    if not (ROOT / "report.json").is_file():
        raise SystemExit("results/joint/report.json is missing; restore it with git checkout results/joint.")
    report = load("report.json")
    candidates = load("candidates.json")
    groups = {f"region_{i:03d}": [] for i in range(8)}
    for row in candidates:
        rid = row["region_id"]
        check(row["candidate_id"], row["metrics"], "agent_" + rid)
        if (
            row["transformations"]
            and row["transformations"]
            != load(row["candidate_id"] + "/response.json")["ops"]
        ):
            raise ValueError("Candidate plan mismatch")
        if row["metrics"]["period_ns"] <= 5:
            groups[rid].append(row)
    budget = report["budget"]

    def feasible(metrics):
        return all(
            sum(m["resources"][k] for m in metrics) <= v for k, v in budget.items()
        )

    def score(rows):
        return sum(r["metrics"]["cycles"] for r in rows), sum(
            bool(r["transformations"]) for r in rows
        )

    choices = [
        rows
        for rows in itertools.product(*groups.values())
        if feasible([r["metrics"] for r in rows])
    ]
    selected = [r for r in candidates if r["candidate_id"] in report["selection"]]
    if (
        tuple(selected) not in choices
        or score(selected) != min(map(score, choices))
        or score(selected)[0] != report["predicted"]
    ):
        raise ValueError("Regional optimum mismatch")
    print(
        f"{len(candidates)} regional candidates, {len(choices)} feasible combinations. Regional sum {score(selected)[0]:,}."
    )
    print("Design           Cycles    Time (ms)    Speedup    DSP   BRAM   URAM")
    designs = report["designs"]
    for i, trial in enumerate(report["fusion_trials"], 1):
        directory = f"fusion_agent_{i}"
        state = load(directory + "/request.json")["state"]
        answer = load(directory + "/response.json")
        if (
            answer != {"pair": trial["pair"]}
            or state["current"] != trial["parent"]
            or not any(row["pair"] == trial["pair"] for row in state["choices"])
            or state["history"] != report["fusion_trials"][: i - 1]
        ):
            raise ValueError("Fusion decision mismatch")
        trial_metrics = designs[trial["name"]]
        improved = (
            trial_metrics["cycles"] < designs[trial["parent"]]["cycles"]
            and trial_metrics["period_ns"] <= 5
            and feasible([trial_metrics])
        )
        if trial["accepted"] != improved:
            raise ValueError("Fusion acceptance mismatch")
    plans = []
    for i in (1, 2):
        answer = load(f"storage_agent_{i}/response.json")
        if answer.get("stop"):
            break
        plans.extend(answer["plans"])
    if plans != report["storage"]:
        raise ValueError("Placement decisions differ from the report")
    if load("final_agent/response.json") != {"design": report["best"]}:
        raise ValueError("Final agent decision mismatch")
    table = load("table.json")
    for name, m in designs.items():
        check(name, m)
        count = m["cycles"]
        ms = count * 5 / 1e6
        gain = designs["baseline"]["cycles"] / count
        r = m["resources"]
        if table[name] != [count, f"{ms:.2f}", f"{gain:.2f}", r["BRAM_18K"], r["URAM"]]:
            raise ValueError("Table mismatch: " + name)
        print(
            f"{name:12} {count:11,} {ms:10.2f} {gain:9.2f}x {r['DSP']:6} {r['BRAM_18K']:6} {r['URAM']:6}"
        )
    best = min(
        (n for n, m in designs.items() if m["period_ns"] <= 5 and feasible([m])),
        key=lambda n: (designs[n]["cycles"], designs[n]["resources"]["LUT"]),
    )
    if best != report["best"]:
        raise ValueError("Unexpected best design")
    print("Best feasible design:", best)


if __name__ == "__main__":
    main()
