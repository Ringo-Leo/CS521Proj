"""Check complete designs on fresh inputs without changing search artifacts."""

import argparse
import shutil
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import torch

from mlir_agent.driver import save_json
from mlir_agent.evaluation import NumericalEvaluator
from mlir_agent.hls import check_cpp


def check(model, dest, designs):
    dest.mkdir(parents=True, exist_ok=True)
    torch.set_num_threads(1)
    net = torch.export.load(model).module()
    generator = torch.Generator().manual_seed(20261215)
    cases = []
    with torch.no_grad():
        for _ in range(32):
            x = torch.randn((1, 32, 128), generator=generator)
            cases.append({"inputs": (x,), "output": net(x)})
    reference = dest / "reference.pt"
    torch.save({"cases": cases}, reference)

    def evaluate(item):
        label, src = item.split("=", 1)
        folder = dest / label
        folder.mkdir()
        src = Path(src)
        for filename in ("design.cpp", "abi.json", "weights.bin"):
            shutil.copyfile(src / filename, folder / filename)
        errors = check_cpp(folder, cases)
        result = NumericalEvaluator(reference).evaluate(src / "design.mlir", folder)
        if result["status"] != "passed" or result["cases"] != len(cases):
            raise ValueError(f"Holdout failed for {label}")
        summary = {
            "samples": len(cases),
            "max_abs_cpp": max(errors),
            "max_abs_iree": max(r["max_abs_error"] for r in result["outputs"]),
        }
        print(label, summary, flush=True)
        save_json(folder / "summary.json", summary)

    with ThreadPoolExecutor(3) as pool:
        list(pool.map(evaluate, designs))


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("model", type=Path)
    p.add_argument("dest", type=Path)
    p.add_argument("designs", nargs="+")
    check(**vars(p.parse_args()))
