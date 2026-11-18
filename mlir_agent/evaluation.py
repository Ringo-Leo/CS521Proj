"""Replaceable correctness evaluator and explicitly analytical schedule proxy."""
import json
import math
import os
from pathlib import Path
import subprocess
import sys


class NumericalEvaluator:
    def __init__(self, reference, rtol=1e-4, atol=1e-5, timeout=120):
        self.reference = str(Path(reference).resolve())
        self.rtol, self.atol, self.timeout = rtol, atol, timeout

    def evaluate(self, mlir_path, folder):
        folder = Path(folder)
        folder.mkdir(parents=True, exist_ok=True)
        result_path = folder / "numerical.json"
        argv = [sys.executable, "-m", "mlir_agent.numerical_worker", str(Path(mlir_path).resolve()),
                self.reference, str(result_path), str(self.rtol), str(self.atol)]
        env = os.environ.copy()
        root = str(Path(__file__).resolve().parent.parent)
        env["PYTHONPATH"] = root + os.pathsep + env.get("PYTHONPATH", "")
        try:
            process = subprocess.run(argv, capture_output=True, text=True, timeout=self.timeout, env=env)
            (folder / "numerical.log").write_text(process.stdout + process.stderr)
            if result_path.exists():
                return json.loads(result_path.read_text())
            raise RuntimeError(f"Numerical worker exit {process.returncode}: {process.stderr[-3000:]}")
        except Exception as exc:
            result = {"status": "error", "backend": "iree_llvm_cpu",
                      "diagnostic": f"{type(exc).__name__}: {exc}"}
            result_path.write_text(json.dumps(result, indent=2))
            return result


class AnalyticalCostModel:
    """Estimate compute and scratch storage for one dedicated region.

    Assumes fixed lanes and f32 tile-local scratch buffers in a future HLS mapping.
    Tiling alone does NOT increase lane count. Local buffers are hypothetical,
    not a claim that these buffers or DSPs already exist in emitted hardware.
    """
    def __init__(self, lanes=1):
        if lanes < 1:
            raise ValueError("lanes must be positive")
        self.lanes = lanes

    def estimate(self, graph, region_id, actions):
        ops = [o for o in graph["operations"] if o.get("region_id") == region_id
               and o.get("loop_extents")]
        work = 0
        unknown = 0
        peak_bytes = 0
        for op in ops:
            extents = op["loop_extents"]
            if any(x is None or x < 0 for x in extents):
                unknown += 1
                continue
            work += math.prod(extents)
            peak_bytes = max(peak_bytes, 4 * sum(extents))
        tiles = [a["options"]["sizes"] for a in actions if a.get("pass") == "tile"]
        overhead = 0
        if tiles:
            sizes = tiles[-1]
            for op in ops:
                dims = op["loop_extents"]
                if len(dims) == len(sizes) and all(d is not None and d > 0 for d in dims):
                    overhead += math.prod(math.ceil(d / t) if t else 1 for d, t in zip(dims, sizes))
            # Conservative upper bound on three f32 rank-r tile buffers.
            peak_bytes = max(peak_bytes, 3 * 4 * math.prod(t or 1 for t in sizes))
        return {"kind": "analytical_estimate", "model": "region_fixed_lane_proxy",
                "latency_estimate": math.ceil(work / self.lanes) + overhead,
                "latency_unit": "abstract_cycles", "dsp_estimate": self.lanes,
                "dsp_unit": "assumed_MAC_lanes", "bram_estimate": math.ceil(peak_bytes / 2304),
                "bram_unit": "assumed_18Kib_blocks", "work_iterations": work,
                "unknown_extent_operations": unknown,
                "assumptions": ["one cycle per Linalg iteration per fixed lane; scalar math costs omitted",
                    "one abstract cycle per tile; no communication or overlap model",
                    "hypothetical f32 tile scratch buffers; no HLS mapping emitted",
                    "tiling does not create parallel lanes; no synthesis or timing measurements"]}
