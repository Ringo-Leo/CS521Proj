"""Use registered MLIR dialects and real SSA operations, never text matching."""
import hashlib
from pathlib import Path

from torch_mlir import ir
# Importing extensions registers Transform Dialect support with the context.
from torch_mlir.dialects import transform  # noqa: F401
from torch_mlir.dialects.transform import structured  # noqa: F401


def context():
    ctx = ir.Context()
    ctx.load_all_available_dialects()
    return ctx


def walk(op, path="root", parent=None):
    yield path, op, parent
    for ri, region in enumerate(op.regions):
        for bi, block in enumerate(region.blocks):
            for oi, child in enumerate(block.operations):
                yield from walk(child.operation, f"{path}/{ri}/{bi}/{oi}", path)


def digest(text):
    return hashlib.sha256(text.encode()).hexdigest()


def canonical_text(module):
    # Includes dense_resource payloads so saved artifacts are self-contained.
    return str(module) + "\n"


def loop_kinds(op):
    if op.name == "linalg.matmul":
        return ["parallel", "parallel", "reduction"]
    if op.name == "linalg.batch_matmul":
        return ["parallel", "parallel", "parallel", "reduction"]
    if op.name == "linalg.generic":
        return ["reduction" if "reduction" in str(a) else "parallel"
                for a in op.attributes["iterator_types"]]
    return []


def loop_extents(op):
    def shape(value):
        return list(ir.RankedTensorType(value.type).shape)
    try:
        if op.name == "linalg.matmul":
            a, b = shape(op.operands[0]), shape(op.operands[1])
            return [a[0], b[1], a[1]]
        if op.name == "linalg.batch_matmul":
            a, b = shape(op.operands[0]), shape(op.operands[1])
            return [a[0], a[1], b[2], a[2]]
        if op.name == "linalg.generic":
            sizes = [None] * len(loop_kinds(op))
            for value, attr in zip(op.operands, op.attributes["indexing_maps"]):
                for dim, expression in zip(shape(value), ir.AffineMapAttr(attr).value.results):
                    if isinstance(expression, ir.AffineDimExpr) and dim >= 0:
                        sizes[expression.position] = dim
            return sizes
    except (ValueError, IndexError):
        pass
    return []


def analyze_text(text):
    with context():
        module = ir.Module.parse(text)
        module.operation.verify()
        entries = list(walk(module.operation))
        definitions = {result: key for key, op, _ in entries for result in op.results}
        operations = []
        counts = {}
        regions = {}
        for key, op, parent in entries:
            counts[op.name] = counts.get(op.name, 0) + 1
            entry = {
                "id": key, "name": op.name, "parent": parent,
                "operand_types": [str(v.type) for v in op.operands],
                "result_types": [str(v.type) for v in op.results],
                "producers": [definitions.get(v) for v in op.operands],
                "loop_kinds": loop_kinds(op),
                "loop_extents": loop_extents(op),
            }
            region_id = regions.get(parent)
            if "agent.region_id" in op.attributes:
                region_id = ir.StringAttr(op.attributes["agent.region_id"]).value
            regions[key] = region_id
            entry["region_id"] = region_id
            if op.name == "func.func":
                entry["symbol"] = ir.StringAttr(op.attributes["sym_name"]).value
            if op.name == "func.call":
                entry["callee"] = ir.FlatSymbolRefAttr(op.attributes["callee"]).value
            if op.name.startswith("linalg.") and op.name not in ("linalg.yield", "linalg.index"):
                # Show indexing maps and scalar region semantics, without model weights.
                entry["ir"] = op.get_asm(use_local_scope=True, large_elements_limit=0,
                                         large_resource_limit=0)
            operations.append(entry)
        return {"sha256": digest(text), "verified": True,
                "operation_counts": counts, "operations": operations}


def analyze_file(path):
    return analyze_text(Path(path).read_text())
