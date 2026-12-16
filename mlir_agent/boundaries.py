"""Identify shared allocations after bufferization. Only call-to-call buffers qualify."""

import math

from torch_mlir import ir


def boundary_buffers(module):
    main = next(
        fn
        for fn in module.body.operations
        if fn.operation.name == "func.func"
        and fn.attributes["sym_name"].value == "main"
    )
    body = [op.operation for op in main.regions[0].blocks[0].operations]
    for index, alloc in enumerate(op for op in body if op.name == "memref.alloc"):
        calls = [
            op.attributes["callee"].value
            for op in body
            if op.name == "func.call" and alloc.result in op.operands
        ]
        if len(set(calls)) < 2:
            continue
        t = alloc.result.type
        yield (
            alloc,
            dict(
                id=index,
                calls=calls,
                bytes=math.prod(t.shape) * t.element_type.width // 8,
            ),
        )


def place(module, ids):
    buffers = {meta["id"]: op for op, meta in boundary_buffers(module)}
    if (
        not isinstance(ids, list)
        or not ids
        or any(type(i) != int or i not in buffers for i in ids)
        or len(set(ids)) != len(ids)
    ):
        raise ValueError("Expected distinct cross-function buffer IDs")
    for i in ids:
        buffers[i].attributes["agent.on_chip"] = ir.UnitAttr.get()
    module.operation.verify()


def validate_storage(plan, buffers):
    """Check disjoint placement sets against actual allocation IDs."""
    if not isinstance(plan, dict) or set(plan) != {"auto", "bram", "uram"}:
        raise ValueError("Expected auto, bram and uram arrays")
    allowed = {b["id"] for b in buffers}
    placements = {}
    for impl, ids in plan.items():
        if not isinstance(ids, list):
            raise ValueError("Expected a list of buffer IDs")
        for i in ids:
            if type(i) != int or i not in allowed or i in placements:
                raise ValueError("Invalid or repeated shared buffer")
            placements[i] = impl
    if not placements:
        raise ValueError("Use stop to keep the original placement")
    return tuple(sorted(placements.items()))


def apply_storage(module, plan):
    entries = list(boundary_buffers(module))
    placements = validate_storage(plan, [b for _, b in entries])
    allocs = {b["id"]: a for a, b in entries}
    place(module, [i for i, _ in placements])
    for i, impl in placements:
        if impl != "auto":
            allocs[i].attributes["agent.storage"] = ir.StringAttr.get(impl)
    module.operation.verify()
