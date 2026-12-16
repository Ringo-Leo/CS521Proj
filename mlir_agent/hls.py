"""Lower static MLIR to SCF and emit flat-array C++ for Vitis HLS."""

import ctypes
import json
import math
import re
import subprocess

import numpy as np
from torch_mlir import ir
from torch_mlir.passmanager import PassManager

from .circt_bridge import CirctLoops
from .directives import bind, strategies
from .ir_utils import context, walk

PIPELINE = (
    "builtin.module(one-shot-bufferize{bufferize-function-boundaries "
    "function-boundary-type-conversion=identity-layout-map},buffer-results-to-out-params,"
    "func.func(convert-linalg-to-loops),lower-affine,canonicalize,cse)"
)
TYPES = {
    "f32": "float",
    "f64": "double",
    "index": "int",
    "i64": "long long",
    "i1": "bool",
}
BINARY = {
    "arith.addf": "+",
    "arith.mulf": "*",
    "arith.divf": "/",
    "arith.subf": "-",
    "arith.addi": "+",
    "arith.muli": "*",
    "arith.subi": "-",
}


def size(t):
    if not t.has_static_shape:
        raise ValueError(f"Dynamic memory: {t}")
    return math.prod(t.shape)


def declaration(t, name):
    if isinstance(t, ir.MemRefType):
        return f"{TYPES[str(t.element_type)]} {name}[{size(t)}]"
    return f"{TYPES[str(t)]} {name}"


def offset(t, indices):
    strides, _ = t.get_strides_and_offset()
    if len(indices) != len(strides) or any(s <= 0 for s in strides):
        raise ValueError(f"Unsupported layout: {t}")
    return " + ".join(f"{i}*{s}" for i, s in zip(indices, strides)) or "0"


def weights(module):
    # torch-mlir exposes resource attributes as opaque attributes. Each serialized
    # blob begins with a four-byte alignment field, followed by the tensor data.
    blobs = dict(re.findall(r'([\w.]+): "0x([0-9A-Fa-f]+)"', str(module)))
    data = bytearray()
    addresses = {}
    for op in module.body.operations:
        if op.operation.name != "memref.global":
            continue
        attr = op.attributes["initial_value"]
        key = re.match(r"dense_resource<([^>]+)>", str(attr))
        raw = (
            bytes.fromhex(blobs[key[1]])[4:]
            if key
            else np.asarray(ir.DenseElementsAttr(attr)).tobytes()
        )
        if str(attr.type.element_type) != "f32" or len(raw) != size(attr.type) * 4:
            raise ValueError("Expected packed f32 weights")
        addresses[op.attributes["sym_name"].value] = f"(weights + {len(data) // 4})"
        data.extend(raw)
    return addresses, data


def accesses(value):
    read = write = False
    for use in value.uses:
        op = use.owner
        if op.name in (
            "memref.collapse_shape",
            "memref.expand_shape",
            "memref.subview",
        ):
            r, w = accesses(op.result)
            read |= r
            write |= w
        elif op.name == "memref.load" or (
            op.name == "memref.copy" and use.operand_number == 0
        ):
            read = True
        elif op.name in ("memref.store", "memref.copy"):
            write = True
        else:
            raise ValueError(op.name)
    return read, write


class Emitter:
    def __init__(self, addresses):
        self.addresses = addresses
        self.calls = {}
        self.lines = ["#include <cmath>"]
        self.scratch = {"f32": 0, "f64": 0}

    def function(self, fn):
        name = fn.attributes["sym_name"].value
        self.top = name == "main"
        block = fn.regions[0].blocks[0]
        self.values = {v: f"a{i}" for i, v in enumerate(block.arguments)}
        args = [declaration(v.type, n) for v, n in self.values.items()]
        if self.top:
            result = list(block.operations)[-1].operands
            if len(args) != 1 or len(result) != 1:
                raise ValueError("Expected one input and one output")
            self.io = [v.type for v in (block.arguments[0], result[0])]
            if any(str(t.element_type) != "f32" for t in self.io):
                raise ValueError("Expected float32 I/O")
            args.extend(
                [
                    declaration(result[0].type, "out"),
                    "float *weights",
                    "float *work32",
                    "double *work64",
                ]
            )
            name = "encoder"
        self.lines.append('extern "C" void ' + name + "(" + ", ".join(args) + ") {")
        if self.top:
            for port in ("a0", "out", "weights", "work32", "work64"):
                self.lines.append(
                    f"#pragma HLS INTERFACE m_axi port={port} bundle=g_{port} offset=slave"
                )
        else:
            self.lines.append("#pragma HLS INLINE off")
        # Keep individual arithmetic operations off the shared AXI ports.
        # Bufferization can update input arguments in place, so copy back all
        # arguments that are written through a view.
        writeback = []
        if not self.top:
            for v, port in list(self.values.items()):
                if not isinstance(v.type, ir.MemRefType):
                    continue
                local = "local_" + port
                self.values[v] = local
                self.lines.append("  " + declaration(v.type, local) + ";")
                bank_key = f"agent.bank_arg{v.arg_number}"
                if bank_key in fn.attributes:
                    banks = fn.attributes[bank_key].value
                    if banks > 1:
                        self.lines.append(
                            f"  #pragma HLS ARRAY_PARTITION variable={local} cyclic factor={banks} dim=1"
                        )
                prefix = f"  for (int i=0; i<{size(v.type)}; ++i) "
                read, write = accesses(v)
                if read:
                    self.lines.append(prefix + f"{local}[i] = {port}[i];")
                if write:
                    writeback.append(prefix + f"{port}[i] = {local}[i];")
        self.block(block, "  ")
        self.lines.extend(writeback)
        self.lines.append("}")

    def block(self, block, indent):
        def emit(line):
            self.lines.append(indent + line)

        for view in block.operations:
            op = view.operation
            if op in self.calls:
                helper, inputs = self.calls[op]
                emit(helper + "(" + ", ".join(self.values[v] for v in inputs) + ");")
                continue
            k = op.name
            a = [self.values[x] for x in op.operands]
            n = f"v{len(self.values)}"
            if len(op.results) > 1:
                raise ValueError(k)
            if op.results:
                t = op.result.type
                self.values[op.result] = n
            if k == "arith.constant":
                val = op.attributes["value"].value
                self.values[op.result] = {
                    math.inf: "INFINITY",
                    -math.inf: "(-INFINITY)",
                }.get(val, repr(val))
            elif k == "memref.get_global":
                self.values[op.result] = self.addresses[op.attributes["name"].value]
            elif k == "memref.alloc":
                if self.top and "agent.on_chip" not in op.attributes:
                    dtype = str(t.element_type)
                    self.values[op.result] = (
                        f"(work{dtype[1:]} + {self.scratch[dtype]})"
                    )
                    self.scratch[dtype] += size(t)
                else:
                    emit(declaration(t, n) + ";")
                    if "agent.storage" in op.attributes:
                        impl = op.attributes["agent.storage"].value
                        if impl not in {"bram", "uram"}:
                            raise ValueError("Invalid memory implementation")
                        emit(
                            f"#pragma HLS BIND_STORAGE variable={n} type=ram_2p impl={impl}"
                        )
                    if "agent.cyclic" in op.attributes:
                        banks = op.attributes["agent.cyclic"].value
                        if banks > 1:
                            emit(
                                f"#pragma HLS ARRAY_PARTITION variable={n} cyclic factor={banks} dim=1"
                            )
            elif k in ("memref.collapse_shape", "memref.expand_shape"):
                self.values[op.result] = a[0]
            elif k == "memref.subview":
                dynamic = iter(a[1:])
                indices = [
                    next(dynamic) if x < 0 else str(x)
                    for x in op.attributes["static_offsets"]
                ]
                self.values[op.result] = (
                    f"({a[0]} + {offset(op.operands[0].type, indices)})"
                )
            elif k == "scf.for":
                if len(a) != 3:
                    raise ValueError("Loop-carried SSA values unsupported")
                inner = op.regions[0].blocks[0]
                self.values[inner.arguments[0]] = n
                emit(f"for (int {n} = {a[0]}; {n} < {a[1]}; {n} += {a[2]}) {{")
                if not any(x.operation.name == "scf.for" for x in inner.operations):
                    if any(
                        x.operation.name == "memref.store"
                        and isinstance(x.operands[1].owner, ir.OpView)
                        and x.operands[1].owner.name == "memref.subview"
                        for x in inner.operations
                    ):
                        emit("#pragma HLS LOOP_FLATTEN off")
                    reduction = any(
                        x.operation.name == "memref.store"
                        and inner.arguments[0] not in list(x.operands)[2:]
                        for x in inner.operations
                    )
                    ii = (
                        op.attributes["agent.ii"].value
                        if "agent.ii" in op.attributes
                        else (12 if reduction else 1)
                    )
                    emit(f"#pragma HLS PIPELINE II={ii}")
                    if "agent.unroll" in op.attributes:
                        factor = op.attributes["agent.unroll"].value
                        if factor > 1:
                            emit(f"#pragma HLS UNROLL factor={factor}")
                self.block(inner, indent + "  ")
                emit("}")
            elif k == "memref.store":
                emit(f"{a[1]}[{offset(op.operands[1].type, a[2:])}] = {a[0]};")
            elif k in ("memref.copy", "func.return"):
                if not a or (len(a) == 2 and a[0] == a[1]):
                    continue
                dest = "out" if k == "func.return" else a[1]
                for v in op.operands:
                    if v.type.get_strides_and_offset()[0] != [
                        math.prod(v.type.shape[i + 1 :]) for i in range(v.type.rank)
                    ]:
                        raise ValueError("Non-contiguous copy")
                emit(
                    f"for (int i=0; i<{size(op.operands[0].type)}; ++i) {dest}[i] = {a[0]}[i];"
                )
            elif k == "func.call":
                emit(op.attributes["callee"].value + "(" + ", ".join(a) + ");")
            elif k == "scf.yield":
                continue
            else:
                if k == "memref.load":
                    expr = f"{a[0]}[{offset(op.operands[0].type, a[1:])}]"
                elif k in BINARY:
                    expr = f"{a[0]} {BINARY[k]} {a[1]}"
                elif k in (
                    "arith.extf",
                    "arith.truncf",
                    "arith.index_cast",
                    "arith.sitofp",
                ):
                    expr = a[0]
                elif k == "arith.maximumf":
                    expr = f"std::fmax({a[0]}, {a[1]})"
                elif k == "arith.cmpf" and op.attributes["predicate"].value == 2:
                    expr = f"{a[0]} > {a[1]}"
                elif k == "arith.select":
                    expr = f"{a[0]} ? {a[1]} : {a[2]}"
                elif k in ("math.exp", "math.erf", "math.sqrt"):
                    expr = f"std::{k[5:]}({a[0]})"
                elif k == "math.rsqrt":
                    expr = f"1.0 / std::sqrt({a[0]})"
                else:
                    raise ValueError(f"Unsupported operation {k}")
                if (
                    k == "arith.addf"
                    and str(t) == "f32"
                    and any(
                        x.operation.name == "memref.store"
                        and isinstance(x.operands[1].owner, ir.OpView)
                        and x.operands[1].owner.name == "memref.subview"
                        for x in block.operations
                    )
                ):
                    emit(f"float {n};")
                    emit(
                        f"#pragma HLS BIND_OP variable={n} op=fadd impl=fulldsp latency=8"
                    )
                    emit(f"{n} = {expr};")
                else:
                    emit(f"{declaration(t, n)} = {expr};")


def schedule_tiles(module, plans=()):
    """Run independent columns inside K for tiled matmuls, preserving each sum's order."""
    count = 0
    for _, outer, _ in walk(module.operation):
        if outer.name != "scf.for" or len(outer.operands) != 3:
            continue
        block = outer.regions[0].blocks[0]
        ops = list(block.operations)
        if len(ops) != 2 or ops[0].operation.name != "scf.for":
            continue
        inner = ops[0].operation
        body = inner.regions[0].blocks[0]
        mac = [x.operation for x in body.operations]
        if [x.name for x in mac] != ["memref.load"] * 3 + [
            "arith.mulf",
            "arith.addf",
            "memref.store",
            "scf.yield",
        ]:
            continue
        j, k = block.arguments[0], body.arguments[0]
        left, right, acc, _, _, store, _ = mac
        if (
            len(inner.operands) != 3
            or j in inner.operands
            or left.operands[-1] != k
            or list(right.operands)[-2:] != [k, j]
            or acc.operands[-1] != j
            or k in acc.operands
            or list(store.operands)[1:] != list(acc.operands)
            or not all(
                isinstance(x.operands[0].owner, (ir.Operation, ir.OpView))
                and x.operands[0].owner.name == "memref.subview"
                for x in mac[:3]
            )
        ):
            continue
        if plans and count >= len(plans):
            raise ValueError("Unexpected tiled product")
        if plans and not plans[count][1].get("interchange", True):
            bind(plans[count], inner, mac[:3])
            count += 1
            continue
        for i in range(3):
            outer.operands[i], inner.operands[i] = inner.operands[i], outer.operands[i]
        for op in mac:
            for i, value in enumerate(list(op.operands)):
                if value == j or value == k:
                    op.operands[i] = k if value == j else j
        if plans:
            if count >= len(plans):
                raise ValueError("Unexpected tiled product")
            bind(plans[count], inner, mac[:3])
        count += 1
    if plans and count != len(plans):
        raise ValueError("Lost a scheduled product")
    module.operation.verify()
    return count


def generate(path, folder, external=None, on_chip=None):
    with context(), ir.Location.unknown():
        module = ir.Module.parse(path.read_text())
        plans = strategies(module)
        PassManager.parse(PIPELINE).run(module.operation)
        scheduled = schedule_tiles(module, plans)
        if on_chip is not None:
            from .boundaries import place

            if isinstance(on_chip, dict):
                from .boundaries import apply_storage

                apply_storage(module, on_chip)
            else:
                place(module, on_chip)
        lowered = folder / "loops.mlir"
        lowered.write_text(str(module))
        addresses, data = weights(module)
        (folder / "weights.bin").write_bytes(data)
        emitter = Emitter(addresses)
        if external:
            bridge = CirctLoops()
            emitter.lines.append(bridge.translate(module, folder, external))
            emitter.calls = bridge.calls
        functions = [
            op for op in module.body.operations if op.operation.name == "func.func"
        ]
        for fn in sorted(
            functions, key=lambda x: x.attributes["sym_name"].value == "main"
        ):
            emitter.function(fn)
        spec = {
            "circt_loops": len(emitter.calls),
            "scheduled_tiles": scheduled,
            "scratch": emitter.scratch,
            "shapes": [list(t.shape) for t in emitter.io],
        }
        (folder / "abi.json").write_text(json.dumps(spec, indent=2))
        cpp = folder / "design.cpp"
        cpp.write_text("\n".join(emitter.lines) + "\n")
        return spec


def check_cpp(folder, cases):
    spec = json.loads((folder / "abi.json").read_text())
    subprocess.run(
        [
            "g++",
            "-std=c++17",
            "-O1",
            "-shared",
            "-fPIC",
            "design.cpp",
            "-o",
            "design.so",
        ],
        cwd=folder,
        check=True,
    )
    run = ctypes.CDLL(str((folder / "design.so").resolve())).encoder
    run.argtypes = [ctypes.c_void_p] * 5
    run.restype = None
    w = np.fromfile(folder / "weights.bin", dtype=np.float32)
    errors = []
    for case in cases:
        x = case["inputs"][0].contiguous().numpy().copy()
        expected = case["output"].numpy()
        if [list(x.shape), list(expected.shape)] != spec[
            "shapes"
        ] or x.dtype != np.float32:
            raise ValueError("Reference ABI mismatch")
        y = np.full(expected.shape, np.nan, dtype=np.float32)
        buffers = [
            np.empty(spec["scratch"][t], dtype=d)
            for t, d in (("f32", np.float32), ("f64", np.float64))
        ]
        run(*(arr.ctypes.data for arr in (x, y, w, *buffers)))
        np.testing.assert_allclose(y, expected, rtol=1e-4, atol=1e-5, equal_nan=False)
        errors.append(float(np.max(np.abs(y - expected))))
    (folder / "cpp_errors.json").write_text(json.dumps(errors))
    return errors
