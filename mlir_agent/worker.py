"""One isolated compiler invocation. A native compiler crash cannot commit IR."""
import argparse
import json
from pathlib import Path

from torch_mlir import ir
from torch_mlir.passmanager import PassManager
from torch_mlir.dialects.transform.interpreter import apply_named_sequence

from .ir_utils import canonical_text, context, walk


def apply_builtin(input_path, output_path, action):
    with context():
        module = ir.Module.parse(Path(input_path).read_text())
        module.operation.verify()
        target = dict((key, op) for key, op, _ in walk(module.operation))[action["target"]]
        name = action["pass"]
        if name in ("canonicalize", "cse"):
            pm = PassManager.parse(f"{target.name}({name})")
            pm.enable_verifier(True)
            pm.run(target)
        else:
            if name == "tile":
                sizes = action["options"]["sizes"]
                count = sum(size > 0 for size in sizes)
                result_types = ", ".join(["!transform.any_op"] * (count + 1))
                loops = f", %loops:{count}" if count else ""
                body = (f"%t{loops} = transform.structured.tile_using_for %arg0 "
                        f"tile_sizes {sizes} : (!transform.any_op) -> ({result_types})")
            elif name == "generalize":
                body = "%g = transform.structured.generalize %arg0 : (!transform.any_op) -> !transform.any_op"
            elif name == "interchange":
                body = ("%i = transform.structured.interchange %arg0 iterator_interchange = "
                        f"{action['options']['order']} : (!transform.any_op) -> !transform.any_op")
            else:
                raise ValueError(f"Unknown builtin: {name}")
            script = ("module attributes {transform.with_named_sequence} {\n"
                      "transform.named_sequence @__transform_main(%arg0: !transform.any_op {transform.consumed}) {\n"
                      + body + "\n transform.yield\n}\n}")
            Path(str(output_path) + ".transform.mlir").write_text(script)
            schedule = ir.Module.parse(script)
            schedule.operation.verify()
            apply_named_sequence(target, schedule.body.operations[0], schedule)
        module.operation.verify()
        Path(output_path).write_text(canonical_text(module))
        print("MLIR verifier: PASS; numerical equivalence: NOT CHECKED")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("input")
    parser.add_argument("output")
    parser.add_argument("action")
    args = parser.parse_args()
    apply_builtin(args.input, args.output, json.loads(Path(args.action).read_text()))
