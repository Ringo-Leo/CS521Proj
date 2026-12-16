"""Bind an agent plan to tiled Linalg ops, then transfer it to SCF and MemRef."""

import math
from torch_mlir import ir
from .ir_utils import context, walk

FIELDS = ("unroll", "ii", "partition")
STRATEGY = "agent.strategy"


def targets(module):
    for path, op, _ in walk(module.operation):
        if op.name == "linalg.matmul" and all(
            isinstance(v.owner, (ir.Operation, ir.OpView))
            and v.owner.name == "tensor.extract_slice"
            for v in op.operands
        ):
            yield path, op


def describe(path):
    with context():
        module = ir.Module.parse(path.read_text())
        return [
            dict(
                id=key,
                op=op.name,
                columns=op.operands[1].type.shape[1],
                reduction=op.operands[1].type.shape[0],
            )
            for key, op in targets(module)
        ]


def integer(value):
    return ir.IntegerAttr.get(ir.IntegerType.get_signless(64), value)


def validate(plan, width):
    if set(plan) != set(FIELDS) or any(type(v) is not int for v in plan.values()):
        raise ValueError("Expected integer unroll, ii and partition")
    u, ii, p = (plan[k] for k in FIELDS)
    if (
        u not in (1, 2, 4, 8)
        or p not in (1, 2, 4, 8)
        or ii not in (1, 2, 4)
        or width % u
    ):
        raise ValueError("Unsupported directive or non-divisible unroll")


def annotate(path, output, plans, interchange=None):
    with context():
        module = ir.Module.parse(path.read_text())
        if not plans:
            raise ValueError("Empty strategy")
        for index, ((_, op), plan) in enumerate(
            zip(targets(module), plans, strict=True)
        ):
            if interchange is not None:
                op.attributes["agent.interchange"] = ir.BoolAttr.get(interchange[index])
            validate(plan, op.operands[1].type.shape[1])
            op.attributes[STRATEGY] = ir.DictAttr.get(
                {k: integer(plan[k]) for k in FIELDS}
            )
        module.operation.verify()
        output.write_text(str(module))


def strategies(module):
    # convert-linalg-to-loops erases the original ops. Keep their ordered
    # signatures and reject any mismatched or lost target during lowering.
    result = []
    for _, op in targets(module):
        if STRATEGY in op.attributes:
            plan = {k: op.attributes[STRATEGY][k].value for k in FIELDS}
            validate(plan, op.operands[1].type.shape[1])
            if "agent.interchange" in op.attributes:
                plan["interchange"] = op.attributes["agent.interchange"].value
            result.append(([list(v.type.shape) for v in op.operands], plan))
    return result


def bind(entry, loop, loads):
    shapes, plan = entry
    if shapes != [list(load.operands[0].type.shape) for load in loads]:
        raise ValueError("Scheduled product changed shape during lowering")
    loop.attributes["agent.unroll"] = integer(plan["unroll"])
    loop.attributes["agent.ii"] = integer(plan["ii"])
    for load in loads[1:]:
        buf = load.operands[0].owner.operands[0]
        alloc = buf.owner
        if isinstance(alloc, ir.Block):
            # The emitter copies function buffers to local arrays before the loop.
            fn = alloc.owner.operation
            key = f"agent.bank_arg{buf.arg_number}"
            factor = plan["partition"]
            if key in fn.attributes and fn.attributes[key].value != factor:
                raise ValueError("Conflicting argument bank counts")
            fn.attributes[key] = integer(factor)
            continue
        if (
            not isinstance(alloc, (ir.Operation, ir.OpView))
            or alloc.name != "memref.alloc"
        ):
            raise ValueError("Banking requires a local allocation")
        factor = plan["partition"]
        if math.prod(alloc.result.type.shape) % factor:
            raise ValueError("Incompatible bank count")
        key = "agent.cyclic"
        if key in alloc.attributes and alloc.attributes[key].value != factor:
            raise ValueError("Conflicting bank counts")
        alloc.attributes[key] = integer(factor)
