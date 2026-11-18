import json
from pathlib import Path
import sys
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

import pytest
import torch

from mlir_agent.agents import OpenAIAgent, RegionDemoAgent
from mlir_agent.driver import run_loop
from mlir_agent.evaluation import NumericalEvaluator
from mlir_agent.ir_utils import analyze_file
from mlir_agent.passes import default_registry, PassSpec, options
from mlir_agent.regions import partition_model, validate_scope
from mlir_agent.stage1 import run_stage1


class Agent:
    kind = "test_policy"

    def __init__(self, callback):
        self.callback = callback

    def decide(self, state):
        return self.callback(state)


def test_partition_is_disjoint_and_covers_whole_entry(baseline, tmp_path):
    path = tmp_path / "partitioned.mlir"
    partition = partition_model(baseline, path, region_count=4)
    assert len(partition["regions"]) == 4
    graph = analyze_file(path)
    assert graph["verified"]
    ids = [key for r in partition["regions"] for key in r["source_operation_ids"]]
    assert len(ids) == len(set(ids))
    original = analyze_file(baseline)
    top = [o for o in original["operations"] if o["parent"] == "root/0/0/0"]
    assert set(ids) == {o["id"] for o in top[partition["fixed_prefix_operations"]:-1]}
    assert graph["operation_counts"]["linalg.matmul"] == 6
    assert graph["operation_counts"]["linalg.batch_matmul"] == 2
    assert sum(o["name"] == "func.call" for o in graph["operations"]) == 4
    assert all(o.get("callee") for o in graph["operations"] if o["name"] == "func.call")


def test_hbm_partition_accounts_for_shared_intermediate_once_per_consumer_region(tmp_path):
    source = tmp_path / "source.mlir"
    source.write_text("""
func.func @main(%input: tensor<2x2xf32>) -> tensor<2x2xf32> {
  %a = linalg.matmul ins(%input, %input : tensor<2x2xf32>, tensor<2x2xf32>)
                     outs(%input : tensor<2x2xf32>) -> tensor<2x2xf32>
  %b = linalg.matmul ins(%a, %a : tensor<2x2xf32>, tensor<2x2xf32>)
                     outs(%input : tensor<2x2xf32>) -> tensor<2x2xf32>
  %c = linalg.matmul ins(%a, %b : tensor<2x2xf32>, tensor<2x2xf32>)
                     outs(%input : tensor<2x2xf32>) -> tensor<2x2xf32>
  return %c : tensor<2x2xf32>
}
""")
    output = tmp_path / "partitioned.mlir"
    partition = partition_model(source, output, region_count=2)
    assert [r["partition_cost"]["linalg_operations"] for r in partition["regions"]] == [1, 2]
    assert partition["estimated_hbm_traffic"] == {"read_bytes": 16, "write_bytes": 16, "total_bytes": 32}
    partition = partition_model(source, output, region_count=3)
    assert partition["estimated_hbm_traffic"] == {"read_bytes": 48, "write_bytes": 32, "total_bytes": 80}
    with pytest.raises(ValueError, match="No feasible partition"):
        partition_model(source, output, region_count=2, max_region_work=8)


def test_agent_cannot_target_another_region(baseline, tmp_path):
    path = tmp_path / "partitioned.mlir"
    partition_model(baseline, path, 2)
    def decide(state):
        other = next(o for o in state["graph"]["operations"]
                     if o["region_id"] == "region_001" and o["name"] == "func.func")
        return {"pass": "cse", "target": other["id"], "options": {}}
    report = run_loop(path, Agent(decide), default_registry(), tmp_path / "run",
                      max_steps=1, region_id="region_000")
    assert report["failed"] == 1
    assert "outside" in report["history"][0]["diagnostic"]
    assert report["baseline_sha256"] == report["final_sha256"]


def test_external_backend_cannot_change_other_regions(baseline, tmp_path):
    path = tmp_path / "partitioned.mlir"
    partition_model(baseline, path, 2)
    code = """import sys
from pathlib import Path
from torch_mlir import ir
from mlir_agent.ir_utils import context, canonical_text
from mlir_agent.regions import region_function
with context():
    m = ir.Module.parse(Path(sys.argv[1]).read_text())
    region_function(m, 'region_001').attributes['agent.tamper'] = ir.UnitAttr.get()
    m.operation.verify()
    Path(sys.argv[2]).write_text(canonical_text(m))
"""
    registry = default_registry()
    registry.register(PassSpec("tamper", "Test external scope enforcement", ["func.func"], options(),
                              [sys.executable, "-c", code, "{input}", "{output}"]))
    def decide(state):
        target = next(o["id"] for o in state["graph"]["operations"]
                      if o["region_id"] == "region_000" and o["name"] == "func.func")
        return {"pass": "tamper", "target": target, "options": {}}
    report = run_loop(path, Agent(decide), registry, tmp_path / "run", 1, region_id="region_000")
    assert report["failed"] == 1
    assert "isolation violated" in report["history"][0]["diagnostic"]
    assert report["baseline_sha256"] == report["final_sha256"]


def test_numerical_failure_prevents_candidate_commit(baseline, tmp_path):
    reference = torch.load(baseline.parent / "reference.pt", weights_only=True)
    wrong = tmp_path / "wrong_reference.pt"
    torch.save({"inputs": reference["inputs"], "output": reference["output"] + 10}, wrong)
    def decide(state):
        target = next(o["id"] for o in state["graph"]["operations"] if o["name"] == "linalg.matmul")
        return {"pass": "tile", "target": target, "options": {"sizes": [16, 16, 0]}}
    report = run_loop(baseline, Agent(decide), default_registry(), tmp_path / "run", 1,
                      evaluator=NumericalEvaluator(wrong))
    assert report["applied"] == 0
    assert report["history"][0]["status"] == "numerical_rejected"
    assert report["history"][0]["numerical_validation"]["status"] == "failed"
    assert report["baseline_sha256"] == report["final_sha256"]


def test_stage1_multiple_agents_branches_and_actual_numerics(baseline, tmp_path):
    sessions = []
    def factory(region_id, branch):
        sessions.append((region_id, branch))
        return RegionDemoAgent()
    report = run_stage1(baseline, factory, default_registry(), tmp_path,
                       region_count=2, max_region_work=4_500_000, branches=2, max_steps=4, workers=2,
                       reference=baseline.parent / "reference.pt", numerical_validation="iree")
    assert set(sessions) == {("region_000", 0), ("region_000", 1), ("region_001", 0), ("region_001", 1)}
    assert report["regions"] == 2 and report["agent_sessions"] == 4
    assert report["transformed_candidates"] == 16
    assert report["failed_attempts"] == 0
    assert report["candidate_count"] == report["numerically_checked_candidates"] == 18
    assert report["baseline_validation"]["cases"] == 3
    records = json.loads(Path(report["candidate_database"]).read_text())
    original = (tmp_path / "stage1/baseline.mlir").read_text()
    for record in records:
        assert record["valid"] and record["eligible_for_selection"]
        assert record["cost"]["kind"] == "analytical_estimate"
        assert record["cost"]["work_iterations"] > 0
        validate_scope(original, Path(record["mlir_path"]).read_text(), record["region_id"])
    branch0 = json.loads((tmp_path / "stage1/agents/region_000/branch_000/steps/000/state.json").read_text())
    branch1 = json.loads((tmp_path / "stage1/agents/region_000/branch_001/steps/000/state.json").read_text())
    assert branch0["graph"]["sha256"] == branch1["graph"]["sha256"]
    assert len(branch1["task"]["prior_candidates"]) > 1
    assert "producer_regions" in branch1["task"]


def test_multiagent_llm_protocol_allows_non_demo_sequences(baseline, tmp_path):
    """Mock HTTP LLM chooses generalize BEFORE tile, unlike the demo policy."""
    states = []
    class Handler(BaseHTTPRequestHandler):
        def do_POST(self):
            payload = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
            state = json.loads(payload["messages"][1]["content"])
            states.append(state)
            task = state["task"]
            ops = [o for o in state["graph"]["operations"] if o["region_id"] == task["region_id"]]
            if state["step"] == 0:
                op = next(o for o in ops if o["name"] == "linalg.matmul")
                action = {"pass": "generalize", "target": op["id"], "options": {}}
            elif state["step"] == 1:
                old_id = state["history"][0]["action"]["target"]
                op = next(o for o in ops if o["id"] == old_id)
                tile = 8 if task["branch_index"] else 16
                action = {"pass": "tile", "target": op["id"], "options": {"sizes": [tile, tile, 0]}}
            else:
                action = {"stop": True, "reason": "Mock branch complete"}
            raw = json.dumps({"choices": [{"message": {"content": json.dumps(action)}}]}).encode()
            self.send_response(200)
            self.end_headers()
            self.wfile.write(raw)
        def log_message(self, *args):
            pass
    server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    thread = threading.Thread(target=server.serve_forever, daemon=True)
    thread.start()
    try:
        factory = lambda rid, b: OpenAIAgent("mock-model", f"http://127.0.0.1:{server.server_port}/v1", "test")
        report = run_stage1(baseline, factory, default_registry(), tmp_path,
                           region_count=2, max_region_work=4_500_000, branches=2, max_steps=3, workers=2, numerical_validation="off")
    finally:
        server.shutdown()
        thread.join()
        server.server_close()
    assert report["failed_attempts"] == 0
    assert report["transformed_candidates"] == 6  # duplicate generalize results deduplicated per region
    assert report["numerically_checked_candidates"] == 0
    assert len(states) == 12
    records = json.loads(Path(report["candidate_database"]).read_text())
    assert all(r["transformations"][0]["pass"] == "generalize" for r in records if r["transformations"])
    assert all(not r["eligible_for_selection"] for r in records)


def test_iree_mode_requires_reference(baseline, tmp_path):
    with pytest.raises(ValueError, match="reference.pt"):
        run_stage1(baseline, lambda r, b: RegionDemoAgent(), default_registry(), tmp_path,
                   numerical_validation="iree")
