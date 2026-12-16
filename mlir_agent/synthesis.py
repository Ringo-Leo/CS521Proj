"""Vitis HLS synthesis and resource-constrained regional selection."""

import json
import re
import shutil
import subprocess
import xml.etree.ElementTree as ET

import pulp

RESOURCES = ("DSP", "BRAM_18K", "LUT", "FF", "URAM")
PART = "xcu55c-fsvh2892-2L-e"


def fits(metrics, budget, clock):
    return metrics["period_ns"] <= clock and all(
        metrics["resources"][name] <= limit for name, limit in budget.items()
    )


def read_report(path):
    root = ET.parse(path).getroot()
    area = root.find("AreaEstimates")
    perf = root.find("PerformanceEstimates")
    return {
        "cycles": int(perf.findtext("SummaryOfOverallLatency/Worst-caseLatency")),
        "period_ns": float(perf.findtext("SummaryOfTimingAnalysis/EstimatedClockPeriod")),
        "resources": {k: int(area.findtext("Resources/" + k)) for k in RESOURCES},
        "capacity": {k: int(area.findtext("AvailableResources/" + k)) for k in RESOURCES},
    }


def synthesize(folder, top, part=PART, clock=5.0, reuse=()):
    if not re.fullmatch(r"[a-zA-Z0-9_-]+", part) or not re.fullmatch(r"\w+", top):
        raise ValueError("Invalid part or top")
    script = f"""open_project -reset project
set_top {top}
add_files design.cpp
open_solution -reset sol -flow_target vivado
set_part {{{part}}}
create_clock -period {float(clock)}
csynth_design
exit
"""
    (folder / "run.tcl").write_text(script)
    xml = f"{top}_csynth.xml"
    for root in reuse:
        prior = root / folder.name
        report = prior / "project/sol/syn/report" / xml
        if (
            report.is_file()
            and (prior / "run.tcl").read_text() == script
            and (prior / "design.cpp").read_bytes() == (folder / "design.cpp").read_bytes()
        ):
            shutil.copyfile(report, folder / xml)
            (folder / "reused_from.txt").write_text(str(report.resolve()))
            break
    else:
        with (folder / "vitis.log").open("w") as log:
            subprocess.run(
                ["vitis-run", "--mode", "hls", "--tcl", "run.tcl"],
                cwd=folder,
                stdout=log,
                stderr=subprocess.STDOUT,
                check=True,
                timeout=1800,
            )
        shutil.copyfile(folder / "project/sol/syn/report" / xml, folder / xml)
    result = read_report(folder / xml)
    (folder / "metrics.json").write_text(json.dumps(result, indent=2))
    return result


def select(records, budget):
    """Minimize summed latency for the sequential top, prefer baseline on ties."""
    if not records:
        raise ValueError("Empty candidate set")
    problem = pulp.LpProblem("region_choice", pulp.LpMinimize)
    variables = [pulp.LpVariable(f"x{i}", cat="Binary") for i in range(len(records))]
    regions = sorted({r["region_id"] for r in records})
    for region in regions:
        problem += pulp.lpSum(x for r, x in zip(records, variables) if r["region_id"] == region) == 1
    for key, limit in budget.items():
        problem += (
            pulp.lpSum(x * r["metrics"]["resources"][key] for r, x in zip(records, variables)) <= limit
        )
    problem += pulp.lpSum(
        x * (r["metrics"]["cycles"] * (len(regions) + 1) + bool(r["transformations"]))
        for r, x in zip(records, variables)
    )
    if problem.solve(pulp.PULP_CBC_CMD(msg=False)) != pulp.LpStatusOptimal:
        raise ValueError("No feasible optimal regional selection")
    return [r for r, x in zip(records, variables) if x.value() > 0.5]
