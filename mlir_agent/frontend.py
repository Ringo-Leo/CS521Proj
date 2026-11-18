"""Static torch.export frontend; unsupported models fail with diagnostics."""
import json
from pathlib import Path
import traceback

import torch
from torch_mlir.fx import export_and_import

from .ir_utils import canonical_text


def export_to_mlir(model, example_inputs, output_dir, validation_samples=3):
    """Accept an eval-mode nn.Module and a tuple of static positional inputs."""
    out = Path(output_dir)
    out.mkdir(parents=True, exist_ok=True)
    stage = "pytorch_reference"
    try:
        if model.training:
            raise ValueError("Pass an eval-mode model (model.eval())")
        with torch.no_grad():
            reference = model(*example_inputs)
            cases = [{"inputs": example_inputs, "output": reference}]
            generator = torch.Generator().manual_seed(521)
            for _ in range(max(0, validation_samples - 1)):
                sample = tuple(torch.randn(x.shape, dtype=x.dtype, generator=generator)
                               if isinstance(x, torch.Tensor) and x.is_floating_point() and x.device.type == "cpu"
                               else x for x in example_inputs)
                cases.append({"inputs": sample, "output": model(*sample)})
        torch.save({"inputs": example_inputs, "output": reference, "cases": cases}, out / "reference.pt")
        stage = "torch.export"
        exported = torch.export.export(model, tuple(example_inputs), strict=True)
        torch.export.save(exported, out / "model.pt2")
        (out / "exported_graph.txt").write_text(str(exported.graph))
        stage = "torch_mlir_import"
        raw = export_and_import(exported, output_type="raw")
        raw.operation.verify()
        (out / "torch.mlir").write_text(canonical_text(raw))
        stage = "linalg_on_tensors_lowering"
        lowered = export_and_import(exported, output_type="linalg-on-tensors")
        lowered.operation.verify()
        path = out / "baseline.mlir"
        path.write_text(canonical_text(lowered))
        (out / "frontend.json").write_text(json.dumps({
            "status": "success", "torch": torch.__version__,
            "input_shapes": [list(x.shape) for x in example_inputs],
            "dialect": "linalg-on-tensors", "mlir_verified": True,
            "numerical_validation": "pytorch_reference_saved_only; MLIR execution not checked",
        }, indent=2))
        return path
    except Exception:
        (out / "frontend_failure.json").write_text(json.dumps({
            "status": "failed", "stage": stage, "diagnostic": traceback.format_exc(),
        }, indent=2))
        raise
