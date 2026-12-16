import json
import shutil

import pytest
import torch

from mlir_agent.assembly import assemble, checked_source, fuse, proposals
from mlir_agent.hls import check_cpp, generate
from mlir_agent.ir_utils import digest
from mlir_agent.regions import partition_model
from mlir_agent.synthesis import fits, read_report, select


def test_cost_constrained_selection():
    def candidate(region, cycles, dsp):
        return {
            "region_id": region,
            "transformations": ["tile"] if dsp > 1 else [],
            "metrics": {"cycles": cycles, "resources": {"DSP": dsp}},
        }

    rows = [candidate("A", 100, 1), candidate("A", 10, 3), candidate("B", 50, 1), candidate("B", 20, 3)]
    assert select(rows, {"DSP": 4}) == [rows[1], rows[2]]
    assert select(rows, {"DSP": 6}) == [rows[1], rows[3]]
    with pytest.raises(ValueError):
        select(rows, {"DSP": 1})
    assert not fits({"period_ns": 5.062, "resources": {"DSP": 1}}, {"DSP": 2}, 5)


def test_vitis_report(tmp_path):
    path = tmp_path / "csynth.xml"
    tags = "<DSP>1</DSP><BRAM_18K>2</BRAM_18K><LUT>3</LUT><FF>4</FF><URAM>0</URAM>"
    path.write_text(f"""<profile><AreaEstimates><Resources>{tags}</Resources>
        <AvailableResources>{tags}</AvailableResources></AreaEstimates>
        <PerformanceEstimates><SummaryOfOverallLatency>
        <Worst-caseLatency>4321</Worst-caseLatency></SummaryOfOverallLatency>
        <SummaryOfTimingAnalysis><EstimatedClockPeriod>3.5</EstimatedClockPeriod>
        </SummaryOfTimingAnalysis></PerformanceEstimates></profile>""")
    result = read_report(path)
    assert result["cycles"] == 4321 and result["period_ns"] == 3.5
    assert result["resources"]["BRAM_18K"] == 2


@pytest.mark.skipif(not shutil.which("g++"), reason="requires host C++ compiler")
def test_encoder_assembly_and_fusion(baseline, tmp_path):
    path = tmp_path / "partition.mlir"
    info = partition_model(baseline, path, region_count=8, max_region_work=2500000)
    text = path.read_text()
    records = [{"region_id": r["region_id"], "transformations": []} for r in info["regions"]]
    with pytest.raises(ValueError):
        assemble(text, records[:-1])
    bad = dict(
        records[0],
        mlir_path=path,
        eligible_for_selection=True,
        valid=True,
        mlir_verified=True,
        numerical_validation={"status": "passed"},
        sha256=digest(text + " "),
        candidate_id="changed",
    )
    with pytest.raises(ValueError, match="Unverified"):
        checked_source(text, bad)
    assembled = assemble(text, records)
    first = proposals(assembled)[0]
    assert first["saved_bytes"] > 0
    with pytest.raises(ValueError):
        fuse(assembled, first["pair"][::-1])
    fused = fuse(assembled, first["pair"])
    assert first not in proposals(fused)
    path.write_text(fused)
    generate(path, tmp_path)
    cases = torch.load(baseline.parent / "reference.pt", weights_only=True)["cases"]
    assert len(check_cpp(tmp_path, cases)) == len(cases)
    assert json.loads((tmp_path / "abi.json").read_text())["shapes"][0] == [1, 32, 128]


def test_external_translator(baseline, tmp_path):
    from pathlib import Path

    binary = Path("outputs/vitis-translate")
    if not binary.exists() or not shutil.which("g++"):
        pytest.skip("Build the pinned CIRCT emitter and install g++ for integration tests")
    path = tmp_path / "model.mlir"
    partition_model(baseline, path, region_count=8, max_region_work=2500000)
    spec = generate(path, tmp_path, binary)
    assert spec["circt_loops"] > 0
    assert "circt_loop_0(" in (tmp_path / "circt.cpp").read_text()
    assert (tmp_path / "design.cpp").read_text().count("circt_loop_0(") == 2
    cases = torch.load(baseline.parent / "reference.pt", weights_only=True)["cases"]
    assert len(check_cpp(tmp_path, cases)) == len(cases)
