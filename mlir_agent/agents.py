"""Interchangeable decision providers: live LLM and explicitly offline demo."""
import json
import os
from urllib import request, error


SYSTEM_PROMPT = """You direct a registered MLIR compiler toolchain, one action at a time.
Choose only from the supplied pass registry. Output a JSON object with exactly:
{"pass": "registered_name", "target": "current snapshot operation id", "options": {...}}
or {"stop": true, "reason": "..."}.
Use current operation IDs; transformations replace operations and IDs are snapshot-local.
Passes can be combined and repeated, including nested tiling. Each new action is based on
the latest verified IR graph and execution feedback. Respect pass preconditions, loop rank,
iterator kinds and shapes. Do not repeat unchanged/failed proposals. Do not invent passes,
commands, synthesis numbers, or performance measurements. This prototype demonstrates
compiler orchestration, not a proven performance search. Stop when no useful action remains.
When task is present, you are an independent local optimization agent. Only target IDs
in task.allowed_target_ids may be modified; every other region and the function interface
are immutable. Use whole-model context to understand dependencies. branch_index and
prior_candidates describe independent search branches: explore a different sequence or
configuration, not a fixed prescribed order. Numerical checks and analytical costs are
feedback, not measured HLS results. Preserve correctness and explain your strategy in
the stop reason. Intermediate accepted states are saved as candidate implementations.
"""


class OpenAIAgent:
    """OpenAI-compatible Chat Completions endpoint; no hidden offline fallback."""
    kind = "llm"

    def __init__(self, model, base_url=None, api_key=None, timeout=60, reasoning_effort=None):
        self.reasoning_effort = reasoning_effort
        self.last_metadata = None
        self.model = model
        self.base_url = (base_url or os.getenv("OPENAI_BASE_URL", "https://api.openai.com/v1")).rstrip("/")
        self.api_key = api_key or os.getenv("OPENAI_API_KEY")
        self.timeout = timeout
        if not self.api_key:
            raise ValueError("Live agent requires OPENAI_API_KEY; use --agent demo for an explicitly offline demonstration")

    def decide(self, state, prompt=SYSTEM_PROMPT):
        body = {"model": self.model, "messages": [
            {"role": "system", "content": prompt},
            {"role": "user", "content": json.dumps(state)},
        ], "response_format": {"type": "json_object"}}
        endpoint = "/chat/completions"
        if self.reasoning_effort:
            endpoint = "/responses"
            body = {"model": self.model, "input": body["messages"],
                    "text": {"format": body["response_format"]}, "store": False,
                    "reasoning": {"effort": self.reasoning_effort}, "max_output_tokens": 4096}
        req = request.Request(self.base_url + endpoint,
            data=json.dumps(body).encode(),
            headers={"Authorization": "Bearer " + self.api_key, "Content-Type": "application/json"})
        try:
            with request.urlopen(req, timeout=self.timeout) as response:
                payload = json.load(response)
        except error.HTTPError as exc:
            # Do not log request headers / credentials.
            self.last_metadata = {"http_status": exc.code}
            raise RuntimeError(f"LLM endpoint HTTP {exc.code}") from None
        self.last_metadata = {k: payload.get(k) for k in ("model", "usage", "status")}
        if self.reasoning_effort:
            if payload.get("status") != "completed":
                raise RuntimeError("Incomplete model response")
            parts = [c["text"] for item in payload["output"] if item["type"] == "message"
                     for c in item["content"] if c["type"] == "output_text"]
            return json.loads("".join(parts))
        return json.loads(payload["choices"][0]["message"]["content"])


class RegionDemoAgent:
    """Offline per-region fixture, not autonomous LLM optimization."""
    kind = "offline_region_demo"

    def decide(self, state):
        task = state["task"]
        ops = [o for o in state["graph"]["operations"] if o["region_id"] == task["region_id"]]
        successful = [r for r in state["history"] if r["status"] == "applied"]
        if state["history"] and state["history"][-1]["status"] != "applied":
            return {"stop": True, "reason": "Offline fixture stops after failure or no-op"}
        stage = len(successful)
        if stage >= 4:
            return {"stop": True, "reason": "Offline regional fixture finished"}
        size = 16 if task["branch_index"] % 2 == 0 else 8
        if stage == 0:
            candidates = [o for o in ops if o["name"] in ("linalg.matmul", "linalg.batch_matmul")]
            if not candidates:
                candidates = [o for o in ops if o["name"] == "linalg.generic" and o["loop_kinds"]]
                # The CPU validation backend handles tiled elementwise ops more
                # reliably than already-reduced tensors with tied output buffers.
                candidates.sort(key=lambda o: "reduction" in o["loop_kinds"])
            if not candidates:
                return {"stop": True, "reason": "Region has no transformable demo target"}
            op = candidates[0]
            sizes = [min(size, d) if k == "parallel" and d is not None and d > 1 else 0
                     for k, d in zip(op["loop_kinds"], op["loop_extents"])]
            if not any(sizes):
                return {"stop": True, "reason": "No nontrivial parallel extent for demo tiling"}
            return {"pass": "tile", "target": op["id"],
                    "options": {"sizes": sizes}}
        names = {o["id"]: o["name"] for o in ops}
        nested = [o for o in ops if names.get(o["parent"]) == "scf.for" and o["loop_kinds"]]
        if not nested:
            return {"stop": True, "reason": "No nested demo target"}
        op = nested[0]
        if op["name"] in ("linalg.matmul", "linalg.batch_matmul"):
            return {"pass": "generalize", "target": op["id"], "options": {}}
        if stage in (1, 2):
            parallel = [i for i, k in enumerate(op["loop_kinds"]) if k == "parallel"]
            if len(parallel) < 2:
                return {"stop": True, "reason": "Insufficient parallel iterators for demo interchange"}
            order = list(range(len(op["loop_kinds"])))
            order[parallel[0]], order[parallel[1]] = order[parallel[1]], order[parallel[0]]
            if successful[-1]["action"]["pass"] != "interchange":
                return {"pass": "interchange", "target": op["id"], "options": {"order": order}}
        return {"pass": "tile", "target": op["id"],
                "options": {"sizes": [max(1, size // 2) if k == "parallel" else 0 for k in op["loop_kinds"]]}}
