import hashlib
import json
from pathlib import Path

import pytest
from torch_mlir import ir

from mlir_agent.boundaries import boundary_buffers, place
from mlir_agent.directives import annotate, describe, validate
from mlir_agent.hls import generate
from mlir_agent.ir_utils import context

DATA = Path(__file__).resolve().parents[1] / "results/joint"
SOURCE = DATA / "fusion_2/design.mlir"
needs_archive = pytest.mark.skipif(
    not SOURCE.exists(), reason="requires results/joint/ (committed in this repository)"
)


@needs_archive
def test_joint_plan(tmp_path):
    assert [op["columns"] for op in describe(SOURCE)] == [64] * 4 + [256, 64]
    generate(SOURCE, tmp_path, DATA / "fusion_2")
    loops = (tmp_path / "loops.mlir").read_text()
    assert loops.count("agent.unroll = 8") == loops.count("agent.ii = 1") == 6
    code = (tmp_path / "design.cpp").read_bytes()
    assert code.count(b"#pragma HLS UNROLL factor=8") == 6
    assert (
        hashlib.sha256(code).hexdigest()
        == json.loads((DATA / "fusion_2/hashes.json").read_text())["design.cpp"]
    )


@needs_archive
def test_buffer_placement(tmp_path):
    generate(SOURCE, tmp_path, DATA / "fusion_2")
    with context():
        module = ir.Module.parse((tmp_path / "loops.mlir").read_text())
        buffers = list(boundary_buffers(module))
        assert len(buffers) == 10
        for ids in ([], [0, 0], [False], [999]):
            with pytest.raises(ValueError):
                place(module, ids)
        place(module, [0, 3])
        assert str(module).count("agent.on_chip") == 2


@pytest.mark.parametrize(
    "args", [(True, 1, 1), (3, 1, 1), (1, 0, 1), (1, 1, 3), (1, 1, "2")]
)
def test_reject_bad_parameters(args):
    with pytest.raises(ValueError):
        validate(dict(zip(("unroll", "ii", "partition"), args)), 64)


@needs_archive
def test_mismatched_targets(tmp_path):
    with pytest.raises(ValueError):
        annotate(SOURCE, tmp_path / "bad.mlir", [dict(unroll=4, partition=4, ii=1)])


def test_fusion_choice_is_not_a_byte_ranking():
    from mlir_agent.joint import choose_pair

    menu = [
        {"pair": ["a", "b"], "saved_bytes": 2048},
        {"pair": ["b", "c"], "saved_bytes": 32},
    ]
    assert choose_pair({"pair": ["b", "c"]}, menu) == menu[1]
    assert choose_pair({"stop": True}, menu) is None
    with pytest.raises(ValueError):
        choose_pair({"pair": ["c", "a"]}, menu)


@needs_archive
def test_agent_controls_storage_implementation(tmp_path):
    from mlir_agent.boundaries import validate_storage

    plan = {"auto": [3], "bram": [11], "uram": [0]}
    generate(SOURCE, tmp_path, DATA / "fusion_2", on_chip=plan)
    cpp = (tmp_path / "design.cpp").read_text()
    assert cpp.count("#pragma HLS BIND_STORAGE") == 2
    assert "type=ram_2p impl=bram" in cpp and "type=ram_2p impl=uram" in cpp
    with pytest.raises(ValueError):
        validate_storage({"auto": [1], "bram": [1], "uram": []}, [{"id": 1}])
