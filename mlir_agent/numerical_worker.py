"""Execute actual MLIR via IREE LLVM CPU and compare with saved PyTorch cases."""
import json
import math
from pathlib import Path
import sys
import traceback

import numpy as np
import torch
from torch.utils._pytree import tree_flatten


def validate(mlir_path, reference_path, rtol, atol):
    import iree.compiler as compiler
    import iree.runtime as runtime

    reference = torch.load(reference_path, weights_only=True, map_location="cpu")
    cases = reference.get("cases", [reference])
    binary = compiler.compile_file(mlir_path, target_backends=["llvm-cpu"],
        extra_args=["--iree-llvmcpu-target-cpu=generic"])
    module = runtime.load_vm_flatbuffer(binary, driver="local-task")
    results = []
    passed = True
    for case_id, case in enumerate(cases):
        actual = module.main(*[x.detach().cpu().numpy() for x in case["inputs"]])
        actuals, _ = tree_flatten(actual)
        expected, _ = tree_flatten(case["output"])
        if len(actuals) != len(expected):
            raise ValueError("Output count mismatch")
        for i, (a, e) in enumerate(zip(actuals, expected)):
            a = np.asarray(a.to_host() if hasattr(a, "to_host") else a)
            e = e.detach().cpu().numpy() if isinstance(e, torch.Tensor) else np.asarray(e)
            exact = e.dtype.kind in "biu"
            same = a.shape == e.shape and (np.array_equal(a, e) if exact else
                    np.allclose(a, e, rtol=rtol, atol=atol, equal_nan=False))
            passed = passed and same
            error = float(np.max(np.abs(a.astype(np.float64) - e.astype(np.float64)))) if a.shape == e.shape and a.size else None
            results.append({"case": case_id, "output": i, "passed": bool(same),
                            "max_abs_error": error if error is not None and math.isfinite(error) else None,
                            "comparison": "exact" if exact else "allclose", "shape": list(a.shape)})
    return {"status": "passed" if passed else "failed", "backend": "iree_llvm_cpu",
            "reference": "PyTorch", "cases": len(cases), "rtol": rtol, "atol": atol,
            "outputs": results, "scope": "sampled numerical comparison, not a proof"}


if __name__ == "__main__":
    mlir_path, reference_path, report_path, rtol, atol = sys.argv[1:]
    try:
        report = validate(mlir_path, reference_path, float(rtol), float(atol))
    except Exception:
        report = {"status": "error", "backend": "iree_llvm_cpu", "diagnostic": traceback.format_exc()}
    Path(report_path).write_text(json.dumps(report, indent=2) + "\n")
    sys.exit(0 if report["status"] == "passed" else 1)
