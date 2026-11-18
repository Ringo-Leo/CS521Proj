import json
from pathlib import Path
import sys
import threading
from http.server import BaseHTTPRequestHandler, HTTPServer

import pytest
import torch

from mlir_agent.agents import OpenAIAgent, RegionDemoAgent
from mlir_agent.driver import run_loop
from mlir_agent.frontend import export_to_mlir
from mlir_agent.ir_utils import analyze_file
from mlir_agent.passes import PassSpec, default_registry, options
from mlir_agent.regions import partition_model


class CallbackAgent:
    kind = "test_callback"

    def __init__(self, callback):
        self.callback = callback

    def decide(self, state):
        return self.callback(state)


def target(state, name):
    return next(o["id"] for o in state["graph"]["operations"] if o["name"] == name)


def test_complete_transformer_frontend(baseline):
    graph = analyze_file(baseline)
    # Six learned projections (Q/K/V, attention output, two FFN) and two attention products.
    assert graph["operation_counts"]["linalg.matmul"] == 6
    assert graph["operation_counts"]["linalg.batch_matmul"] == 2
    assert any(any(p is not None for p in o["producers"]) for o in graph["operations"])
    assert not any(name.startswith("torch.") for name in graph["operation_counts"])
    assert any("ir" in op for op in graph["operations"])
    assert "tensor<1x32x128xf32>" in baseline.read_text()
    assert (baseline.parent / "model.pt2").is_file()
    assert (baseline.parent / "reference.pt").is_file()


def test_pass_composition_and_repetition(baseline, tmp_path):
    partitioned = tmp_path / "partitioned.mlir"
    partition_model(baseline, partitioned, region_count=1)
    report = run_loop(partitioned, RegionDemoAgent(), default_registry(), tmp_path, max_steps=8,
                      region_id="region_000", task_context={"branch_index": 0})
    assert report["applied"] == 4
    assert report["failed"] == 0
    assert report["termination"] == "agent_stop"
    actions = [r["action"]["pass"] for r in report["history"] if r["status"] == "applied"]
    assert actions == ["tile", "generalize", "interchange", "tile"]
    assert report["baseline_sha256"] != report["final_sha256"]
    final = analyze_file(tmp_path / "final.mlir")
    assert final["operation_counts"]["scf.for"] == 4
    assert final["operation_counts"]["linalg.matmul"] == 5
    for number in range(4):
        folder = tmp_path / "steps" / f"{number:03d}"
        assert analyze_file(folder / "output.mlir")["verified"]
        assert (folder / "output.mlir.transform.mlir").is_file()
    # The second decision receives the changed graph and previous execution result.
    state = json.loads((tmp_path / "steps/001/state.json").read_text())
    assert state["graph"]["sha256"] == report["history"][0]["current_sha256"]
    assert state["history"][0]["status"] == "applied"


@pytest.mark.parametrize("bad_options", [{"sizes": [16, 16]}, {"sizes": [0, 0, 0]},
                                        {"sizes": [-1, 16, 16]}, {"sizes": [True, 16, 16]}])
def test_invalid_parameters_retain_current_ir(baseline, tmp_path, bad_options):
    agent = CallbackAgent(lambda state: {"pass": "tile", "target": target(state, "linalg.matmul"),
                                         "options": bad_options})
    report = run_loop(baseline, agent, default_registry(), tmp_path, max_steps=1)
    assert report["failed"] == 1
    assert report["applied"] == 0
    assert report["baseline_sha256"] == report["final_sha256"]


def test_invalid_target_feedback_can_be_corrected(baseline, tmp_path):
    def decide(state):
        if state["step"] == 0:
            return {"pass": "tile", "target": "stale_id", "options": {"sizes": [16, 16, 16]}}
        assert state["history"][-1]["status"] == "failed"
        assert "current snapshot" in state["history"][-1]["diagnostic"]
        return {"pass": "tile", "target": target(state, "linalg.matmul"),
                "options": {"sizes": [16, 16, 16]}}
    report = run_loop(baseline, CallbackAgent(decide), default_registry(), tmp_path, max_steps=2)
    assert report["failed"] == 1 and report["applied"] == 1


def test_no_op_is_not_optimization_success(baseline, tmp_path):
    agent = CallbackAgent(lambda state: {"pass": "cse", "target": "root", "options": {}})
    report = run_loop(baseline, agent, default_registry(), tmp_path, max_steps=1)
    assert report["history"][0]["status"] == "no_change"
    assert report["applied"] == 0
    assert report["final_sha256"] == report["baseline_sha256"]


def test_reduction_reordering_is_rejected(baseline, tmp_path):
    graph = analyze_file(baseline)
    op = next(o for o in graph["operations"] if o["name"] == "linalg.generic"
              and o["loop_kinds"] == ["parallel", "parallel", "reduction"])
    with pytest.raises(ValueError, match="reduction"):
        default_registry().validate({"pass": "interchange", "target": op["id"],
                                     "options": {"order": [2, 1, 0]}}, graph)


def test_external_adapter(baseline, tmp_path):
    registry = default_registry()
    registry.load_external(Path(__file__).resolve().parents[1] / "examples/passes.json")
    spec = registry.specs["shengyi_example_tile"]
    spec.argv[0] = sys.executable
    spec.argv[1] = str(Path(__file__).resolve().parents[1] / "examples/shengyi_pass.py")
    agent = CallbackAgent(lambda state: {"pass": spec.name, "target": target(state, "linalg.matmul"),
                                         "options": {"sizes": [16, 16, 16]}})
    result = run_loop(baseline, agent, registry, tmp_path, max_steps=1)
    assert result["applied"] == 1 and result["failed"] == 0


def test_invalid_external_output_is_rolled_back(baseline, tmp_path):
    script = tmp_path / "broken.py"
    script.write_text("import sys\nfrom pathlib import Path\nPath(sys.argv[1]).write_text('module { this is not MLIR }')\n")
    registry = default_registry()
    registry.register(PassSpec("broken", "Test invalid compiler output", ["builtin.module"],
                              options(), [sys.executable, str(script), "{output}"]))
    agent = CallbackAgent(lambda state: {"pass": "broken", "target": "root", "options": {}})
    result = run_loop(baseline, agent, registry, tmp_path / "run", max_steps=1)
    assert result["failed"] == 1
    assert result["baseline_sha256"] == result["final_sha256"]
    assert (tmp_path / "run/steps/000/compiler.log").exists()


def test_native_process_failure_is_rolled_back(baseline, tmp_path):
    registry = default_registry()
    registry.register(PassSpec("crash", "Test compiler failure", ["builtin.module"], options(),
                              [sys.executable, "-c", "import os; os._exit(9)"]))
    result = run_loop(baseline, CallbackAgent(lambda state: {
        "pass": "crash", "target": "root", "options": {}}), registry, tmp_path, max_steps=1)
    assert result["failed"] == 1
    assert "exit 9" in result["history"][0]["diagnostic"]
    assert result["baseline_sha256"] == result["final_sha256"]


def test_timeout_is_rolled_back(baseline, tmp_path):
    registry = default_registry()
    registry.register(PassSpec("slow", "Test compiler timeout", ["builtin.module"], options(),
        [sys.executable, "-c", "import time; time.sleep(10)"], timeout=1))
    result = run_loop(baseline, CallbackAgent(lambda state: {
        "pass": "slow", "target": "root", "options": {}}), registry, tmp_path, max_steps=1)
    assert result["failed"] == 1
    assert "timed out" in result["history"][0]["diagnostic"]
    assert result["baseline_sha256"] == result["final_sha256"]


def test_live_agent_protocol_with_mock_endpoint(baseline, tmp_path):
    """Tests HTTP integration; this is not a live model inference test."""
    requests = []

    class Handler(BaseHTTPRequestHandler):
        def do_POST(self):
            payload = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
            state = json.loads(payload["messages"][1]["content"])
            requests.append(state)
            if len(requests) == 1:
                action = {"pass": "tile", "target": target(state, "linalg.matmul"),
                          "options": {"sizes": [16, 16, 16]}}
            else:
                action = {"stop": True, "reason": "Mock endpoint test complete"}
            response = json.dumps({"choices": [{"message": {"content": json.dumps(action)}}]}).encode()
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(response)

        def log_message(self, *args):
            pass

    server = HTTPServer(("127.0.0.1", 0), Handler)
    thread = threading.Thread(target=server.serve_forever, daemon=True)
    thread.start()
    try:
        agent = OpenAIAgent("mock-model", f"http://127.0.0.1:{server.server_port}/v1", "test-key")
        result = run_loop(baseline, agent, default_registry(), tmp_path, max_steps=3)
    finally:
        server.shutdown()
        thread.join()
        server.server_close()
    assert result["applied"] == 1 and result["termination"] == "agent_stop"
    assert requests[1]["graph"]["sha256"] != requests[0]["graph"]["sha256"]
    assert requests[1]["history"][0]["status"] == "applied"


def test_live_credentials_required(monkeypatch):
    monkeypatch.delenv("OPENAI_API_KEY", raising=False)
    with pytest.raises(ValueError, match="OPENAI_API_KEY"):
        OpenAIAgent("test")


def test_unsupported_model_reports_stage_without_substitution(tmp_path):
    class Unsupported(torch.nn.Module):
        def forward(self, x):
            if x.sum().item() > 0:
                return x * 2
            return x

    with pytest.raises(Exception):
        export_to_mlir(Unsupported().eval(), (torch.ones(1),), tmp_path)
    failure = json.loads((tmp_path / "frontend_failure.json").read_text())
    assert failure["stage"] == "torch.export"
    assert not (tmp_path / "baseline.mlir").exists()
