"""Outline compatible SCF nests for Ringo-Leo/circt's Vitis HLS translator."""

import math
from pathlib import Path
import subprocess

from torch_mlir import ir

from .ir_utils import walk


class CirctLoops:
    def __init__(self):
        self.module = ir.Module.create()
        self.calls = {}

    def outline(self, loop):
        nested = [op for _, op, _ in walk(loop)]
        unsupported = {"memref.subview", "arith.maximumf", "arith.index_cast"}
        if any(op.name in unsupported or op.name.startswith("math.") for op in nested):
            return
        defined = {v for op in nested for v in op.results}
        defined.update(v for op in nested for r in op.regions for b in r.blocks for v in b.arguments)
        inputs, constants = [], []
        for op in nested:
            for v in op.operands:
                if v in defined or v in inputs or v in constants:
                    continue
                if getattr(v.owner, "name", None) == "arith.constant":
                    constants.append(v)
                else:
                    inputs.append(v)
        if any("i64" in str(v.type) for v in inputs):
            return
        name = f"circt_loop_{len(self.calls)}"
        types = [
            ir.MemRefType.get([math.prod(v.type.shape)], v.type.element_type)
            if isinstance(v.type, ir.MemRefType)
            else v.type
            for v in inputs
        ]
        fn = ir.Operation.create(
            "func.func",
            attributes={
                "sym_name": ir.StringAttr.get(name),
                "function_type": ir.TypeAttr.get(ir.FunctionType.get(types, [])),
            },
            regions=1,
            ip=ir.InsertionPoint(self.module.body),
        )
        block = ir.Block.create_at_start(fn.regions[0], types)
        mapping = dict(zip(inputs, block.arguments))
        with ir.InsertionPoint(block):
            for v in constants:
                mapping[v] = v.owner.operation.clone().result
            cloned = loop.clone()
            ir.Operation.create("func.return")
        for _, op, _ in list(walk(cloned)):
            if op.name == "scf.for":
                inner = op.regions[0].blocks[0]
                if not any(x.operation.name == "scf.for" for x in inner.operations):
                    reduction = any(
                        x.operation.name == "memref.store"
                        and inner.arguments[0] not in list(x.operands)[2:]
                        for x in inner.operations
                    )
                    op.attributes["vitis_hls.pipeline"] = ir.Attribute.parse(
                        "{II = 12 : i64}" if reduction else "{II = 1 : i64}"
                    )
            if op.name in ("memref.load", "memref.store"):
                # Preserve the project's flat ABI, even for rank-changing views.
                base = 0 if op.name == "memref.load" else 1
                buf = op.operands[base]
                idx = ir.IndexType.get()
                with ir.InsertionPoint(op):
                    total = None
                    for x, stride in zip(
                        list(op.operands)[base + 1 :], buf.type.get_strides_and_offset()[0], strict=True
                    ):
                        val = mapping.get(x, x)
                        if stride != 1:
                            scale = ir.Operation.create(
                                "arith.constant",
                                results=[idx],
                                attributes={"value": ir.IntegerAttr.get(idx, stride)},
                            ).result
                            val = ir.Operation.create(
                                "arith.muli", operands=[val, scale], results=[idx]
                            ).result
                        total = (
                            val
                            if total is None
                            else ir.Operation.create(
                                "arith.addi", operands=[total, val], results=[idx]
                            ).result
                        )
                    args = [mapping[buf], total]
                    if base:
                        args.insert(0, mapping.get(op.operands[0], op.operands[0]))
                    new = ir.Operation.create(
                        op.name, operands=args, results=[v.type for v in op.results]
                    )
                    if not base:
                        op.result.replace_all_uses_with(new.result)
                    op.erase()
            else:
                for i, v in enumerate(list(op.operands)):
                    if v in mapping:
                        op.operands[i] = mapping[v]
        self.calls[loop] = (name, inputs)

    def translate(self, module, folder, binary):
        for fn in module.body.operations:
            if fn.operation.name == "func.func":
                for op in fn.regions[0].blocks[0].operations:
                    if op.operation.name == "scf.for":
                        self.outline(op.operation)
        self.module.operation.verify()
        if not self.calls:
            raise ValueError("No SCF nests supported by CIRCT")
        source = folder / "circt.mlir"
        source.write_text(str(self.module))
        if isinstance(binary, Path) and binary.is_dir():
            if source.read_bytes() != (binary / "circt.mlir").read_bytes():
                raise ValueError("CIRCT helper IR changed. Rebuild the emitter.")
            code = (binary / "circt.cpp").read_text()
        else:
            code = subprocess.check_output([binary, "--export-vitis-hls", source], text=True)
        (folder / "circt.cpp").write_text(code)
        # All exported operations use native index/float/double/bool types.
        if "ap_uint<" in code or "ap_int<" in code:
            raise ValueError("Unexpected arbitrary precision type")
        return code.replace("#include <ap_int.h>", "")
