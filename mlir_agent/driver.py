"""Bounded propose/apply/verify/feedback loop with transactional IR updates."""
import json
import os
from pathlib import Path
import subprocess
import sys
import traceback

from .ir_utils import analyze_text, canonical_text, context, digest
from torch_mlir import ir
from .regions import scope_ids, validate_scope


def save_json(path, value):
    Path(path).write_text(json.dumps(value, indent=2) + "\n")


def run_loop(baseline, agent, registry, output_dir, max_steps=8, constraints=None,
             region_id=None, evaluator=None, task_context=None, cost_model=None):
    if max_steps < 1:
        raise ValueError("max_steps must be positive")
    out = Path(output_dir).resolve()
    out.mkdir(parents=True, exist_ok=True)
    steps = out / "steps"
    if steps.exists() or (out / "run.json").exists():
        raise ValueError("Output already contains an agent run; choose a fresh output directory")
    steps.mkdir()
    with context():
        module = ir.Module.parse(Path(baseline).read_text())
        module.operation.verify()
        current = canonical_text(module)
    (out / "baseline.mlir").write_text(current)
    snapshot = analyze_text(current)
    baseline_graph = snapshot
    save_json(out / "graph.json", snapshot)
    save_json(out / "pass_registry.json", registry.describe())
    seen = {digest(current)}
    history = []
    termination = "max_steps"
    for step in range(max_steps):
        folder = steps / f"{step:03d}"
        folder.mkdir()
        state = {"step": step, "remaining_steps": max_steps - step,
                 "graph": snapshot, "passes": registry.describe(),
                 "constraints": constraints or {}, "history": history}
        if region_id:
            allowed = scope_ids(current, region_id)
            state["task"] = {**(task_context or {}), "region_id": region_id,
                             "allowed_target_ids": sorted(allowed)}
        else:
            allowed = None
        save_json(folder / "state.json", state)
        (folder / "input.mlir").write_text(current)
        result = {"step": step, "input_sha256": digest(current),
                  "status": "failed", "action": None,
                  "numerical_validation": "not_performed"}
        try:
            action = agent.decide(state)
            result["action"] = action
            save_json(folder / "action.json", action)
            spec = registry.validate(action, snapshot)
            if spec is None:
                result.update(status="stopped", diagnostic=action.get("reason", ""))
                history.append(result)
                save_json(folder / "result.json", result)
                termination = "agent_stop"
                break
            if allowed is not None and action["target"] not in allowed:
                raise ValueError("Target is outside this agent's assigned region")
            output = folder / "output.mlir"
            if spec.argv:
                replacements = {"{input}": str(folder / "input.mlir"),
                                "{output}": str(output),
                                "{action}": str(folder / "action.json")}
                argv = []
                for argument in spec.argv:
                    for key, value in replacements.items():
                        argument = argument.replace(key, value)
                    argv.append(argument)
            else:
                argv = [sys.executable, "-m", "mlir_agent.worker", str(folder / "input.mlir"),
                        str(output), str(folder / "action.json")]
            env = os.environ.copy()
            root = str(Path(__file__).resolve().parent.parent)
            env["PYTHONPATH"] = root + os.pathsep + env.get("PYTHONPATH", "")
            save_json(folder / "command.json", argv)
            process = subprocess.run(argv, capture_output=True, text=True,
                                     timeout=spec.timeout, env=env, shell=False)
            log = process.stdout + process.stderr
            (folder / "compiler.log").write_text(log)
            if process.returncode:
                raise RuntimeError(f"Compiler exit {process.returncode}: {log[-8000:]}")
            # Independently verify every backend's output, including external tools.
            with context():
                candidate = ir.Module.parse(output.read_text())
                candidate.operation.verify()
                changed = canonical_text(candidate)
            if region_id:
                validate_scope(current, changed, region_id)
            result["verifier"] = "passed"
            result["candidate_sha256"] = digest(changed)
            if changed == current:
                result.update(status="no_change", diagnostic="Verified, but IR did not change; current IR retained")
            elif digest(changed) in seen:
                result.update(status="cycle_rejected", diagnostic="Previously seen IR; current IR retained")
            else:
                verdict = evaluator.evaluate(output, folder) if evaluator else {"status": "not_performed"}
                result["numerical_validation"] = verdict
                if verdict["status"] not in ("passed", "not_performed"):
                    result.update(status="numerical_rejected", diagnostic="Numerical validation failed or could not execute; current IR retained")
                else:
                    new_snapshot = analyze_text(changed)
                    current, snapshot = changed, new_snapshot
                    seen.add(digest(current))
                    result.update(status="applied", diagnostic="Transformation changed IR and passed configured checks")
                    if cost_model and region_id:
                        actions = [r["action"] for r in history if r["status"] == "applied"] + [action]
                        result["cost"] = cost_model.estimate(baseline_graph, region_id, actions)
        except subprocess.TimeoutExpired as exc:
            streams = [exc.stdout or "", exc.stderr or ""]
            log = "".join(s.decode(errors="replace") if isinstance(s, bytes) else s for s in streams)
            (folder / "compiler.log").write_text(log)
            result["diagnostic"] = f"Compiler timed out after {exc.timeout}s; current IR retained"
        except Exception as exc:
            result["diagnostic"] = f"{type(exc).__name__}: {exc}"
            (folder / "failure.log").write_text(traceback.format_exc())
        result["current_sha256"] = digest(current)
        history.append(result)
        save_json(folder / "result.json", result)
        save_json(out / "history.json", history)
    (out / "final.mlir").write_text(current)
    save_json(out / "final_graph.json", snapshot)
    save_json(out / "history.json", history)
    report = {"agent_kind": agent.kind, "agent_model": getattr(agent, "model", None),
              "termination": termination,
              "attempts": len(history), "applied": sum(r["status"] == "applied" for r in history),
              "failed": sum(r["status"] in ("failed", "numerical_rejected") for r in history),
              "baseline_sha256": history[0]["input_sha256"] if history else digest(current),
              "final_sha256": digest(current), "final_mlir": str(out / "final.mlir"),
              "final_mlir_verified": True,
              "numerical_validation": "performed_per_applied_candidate" if evaluator else "not_performed",
              "performance_evaluation": "not_performed", "history": history}
    save_json(out / "run.json", report)
    return report
