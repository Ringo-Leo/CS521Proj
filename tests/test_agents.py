"""Provider selection and the Claude agent's HTTP protocol (mock endpoint, no live inference)."""
import json
import threading
from http.server import BaseHTTPRequestHandler, HTTPServer

import pytest

from mlir_agent.agents import ClaudeAgent, OpenAIAgent, make_agent, resolve_provider


def test_resolve_provider(monkeypatch):
    monkeypatch.delenv("OPENAI_API_KEY", raising=False)
    monkeypatch.delenv("ANTHROPIC_API_KEY", raising=False)
    assert resolve_provider() == "openai"
    assert resolve_provider(model="claude-opus-5-5") == "anthropic"
    assert resolve_provider(model="gpt-6.3-astra") == "openai"
    monkeypatch.setenv("ANTHROPIC_API_KEY", "test")
    assert resolve_provider() == "anthropic"
    monkeypatch.setenv("OPENAI_API_KEY", "test")
    assert resolve_provider() == "openai"
    assert resolve_provider("anthropic") == "anthropic"
    with pytest.raises(ValueError):
        resolve_provider("other")


def test_claude_credentials_required(monkeypatch):
    monkeypatch.delenv("ANTHROPIC_API_KEY", raising=False)
    with pytest.raises(ValueError, match="ANTHROPIC_API_KEY"):
        ClaudeAgent()


def serve(replies):
    """Mock /v1/messages: records request bodies, returns queued replies."""
    seen = []

    class Handler(BaseHTTPRequestHandler):
        def do_POST(self):
            seen.append((self.path, {k.lower(): v for k, v in self.headers.items()},
                         json.loads(self.rfile.read(int(self.headers["Content-Length"])))))
            body = json.dumps(replies.pop(0)).encode()
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def log_message(self, *args):
            pass

    server = HTTPServer(("127.0.0.1", 0), Handler)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    return server, seen


def message(text, stop="end_turn"):
    return {"id": "msg_1", "type": "message", "role": "assistant", "model": "claude-opus-5-5",
            "content": [{"type": "thinking", "thinking": "", "signature": "x"},
                        {"type": "text", "text": text}],
            "stop_reason": stop, "stop_sequence": None,
            "usage": {"input_tokens": 10, "output_tokens": 5}}


def test_claude_agent_with_mock_endpoint():
    pytest.importorskip("anthropic")
    action = {"pass": "tile", "target": "op1", "options": {"sizes": [16, 16, 0]}}
    server, seen = serve([message(json.dumps(action)),
                          message("```json\n{\"stop\": true, \"reason\": \"done\"}\n```"),
                          message("", stop="refusal")])
    try:
        agent = make_agent("anthropic", api_key="test-key", effort="high",
                           base_url=f"http://127.0.0.1:{server.server_port}")
        assert isinstance(agent, ClaudeAgent) and agent.model == "claude-opus-5-5"
        assert agent.decide({"step": 0}, "PROMPT") == action
        assert agent.decide({"step": 1}, "PROMPT") == {"stop": True, "reason": "done"}
        with pytest.raises(RuntimeError, match="declined"):
            agent.decide({"step": 2}, "PROMPT")
    finally:
        server.shutdown()
        server.server_close()
    path, headers, body = seen[0]
    assert path.startswith("/v1/messages")
    assert "test-key" in (headers.get("x-api-key", ""), headers.get("authorization", "").removeprefix("Bearer "))
    assert body["model"] == "claude-opus-5-5"
    assert body["system"].startswith("PROMPT")
    assert json.loads(body["messages"][0]["content"]) == {"step": 0}
    assert body["output_config"] == {"effort": "high"}
    assert body["fallbacks"] == "default"
    assert agent.last_metadata["status"] == "refusal"


def test_make_agent_openai_default(monkeypatch):
    monkeypatch.delenv("ANTHROPIC_API_KEY", raising=False)
    agent = make_agent(api_key="k", effort="high")
    assert isinstance(agent, OpenAIAgent)
    assert agent.model == "gpt-6.3-astra" and agent.reasoning_effort == "high"
