"""Fixed, disjoint, topological partitions with explicit function interfaces."""
import math
from pathlib import Path

from torch_mlir import ir

from .ir_utils import canonical_text, context, walk, digest, loop_extents

def region_function(module, region_id):
    matches = [op.operation for op in module.body.operations
               if op.operation.name == "func.func"
               and "agent.region_id" in op.operation.attributes
               and ir.StringAttr(op.operation.attributes["agent.region_id"]).value == region_id]
    if len(matches) != 1:
        raise ValueError(f"Expected exactly one function for region {region_id}")
    return matches[0]


def _outline(module, members, region_id, symbol):
    nested = [op for member in members for _, op, _ in walk(member)]
    defined = {v for op in nested for v in op.results}
    for op in nested:
        for region in op.regions:
            for block in region.blocks:
                defined.update(block.arguments)
    inputs = []
    for op in nested:
        for value in op.operands:
            if value not in defined and value not in inputs:
                inputs.append(value)
    member_set = set(nested)
    outputs = [v for op in members for v in op.results
               if any(use.owner not in member_set for use in v.uses)]
    types = [v.type for v in outputs]
    signature = ir.FunctionType.get([v.type for v in inputs], types)
    function = ir.Operation.create("func.func", attributes={
        "sym_name": ir.StringAttr.get(symbol), "sym_visibility": ir.StringAttr.get("private"),
        "function_type": ir.TypeAttr.get(signature), "agent.region_id": ir.StringAttr.get(region_id),
    }, regions=1, ip=ir.InsertionPoint(module.body))
    block = ir.Block.create_at_start(function.regions[0], [v.type for v in inputs])
    call = ir.Operation.create("func.call", results=types, operands=inputs,
        attributes={"callee": ir.FlatSymbolRefAttr.get(symbol)}, ip=ir.InsertionPoint(members[0]))
    # Replace external uses only. Internal dataflow must stay inside the region.
    for old, new in zip(outputs, call.results):
        for use in list(old.uses):
            if use.owner not in member_set:
                use.owner.operands[use.operand_number] = new
    ret = ir.Operation.create("func.return", operands=outputs, ip=ir.InsertionPoint(block))
    mapping = dict(zip(inputs, block.arguments))
    for member in members:
        member.move_before(ret)
    for op in nested:
        for i, value in enumerate(list(op.operands)):
            if value in mapping:
                op.operands[i] = mapping[value]
    return {"region_id": region_id, "symbol": symbol,
            "interface": {"inputs": [str(v.type) for v in inputs],
                          "outputs": [str(v.type) for v in outputs]},
            "source_operations": [op.name for op in members]}


def _elements(value):
    if isinstance(value.type, ir.RankedTensorType) and value.type.has_static_shape:
        return math.prod(value.type.shape)
    raise ValueError(f"Partition cost requires a statically shaped tensor, got {value.type}")


def _value_bytes(value):
    element = value.type
    count = 1
    if isinstance(element, ir.RankedTensorType):
        count = _elements(value)
        element = element.element_type
    if isinstance(element, (ir.IntegerType, ir.FloatType)):
        return (count * element.width + 7) // 8
    if isinstance(element, ir.IndexType):
        return 8 * count
    raise ValueError(f"Cannot estimate partition traffic for {value.type}")


def _interval_costs(operations, returned):
    producers = {value: index for index, op in enumerate(operations) for value in op.results}
    uses = []
    last_use = {}
    for index, op in enumerate(operations):
        operands = {value for _, nested, _ in walk(op) for value in nested.operands
                    if value in producers}
        uses.append(operands)
        for value in operands:
            last_use[value] = index
    sizes = {value: _value_bytes(value) for value, end in last_use.items()
             if end > producers[value]}
    writes_start = [0] * len(operations)
    writes_end = [[] for _ in operations]
    for value, size in sizes.items():
        if value not in returned:
            source = producers[value]
            writes_start[source] += size
            writes_end[last_use[value]].append((source, size))

    compute = [op.name.startswith("linalg.") for op in operations]
    weights = []
    for op, is_compute in zip(operations, compute):
        weight = 0
        if is_compute:
            extents = loop_extents(op)
            if extents and all(n is not None and n >= 0 for n in extents):
                weight = math.prod(extents)
            else:
                weight = sum(_elements(value) for value in op.results)
        weights.append(weight)

    costs = {}
    for start in range(len(operations)):
        read_values = set()
        work = count = read = write = 0
        for index in range(start, len(operations)):
            work += weights[index]
            count += compute[index]
            for value in uses[index]:
                if producers[value] < start and value not in read_values:
                    read_values.add(value)
                    read += sizes[value]
            # A produced value stops contributing a write once all its consumers are inside.
            write += writes_start[index]
            write -= sum(size for source, size in writes_end[index] if source >= start)
            if count:
                costs[start, index + 1] = {
                    "linalg_operations": count, "work_units": work,
                    "hbm_read_bytes": read, "hbm_write_bytes": write,
                }
    return costs


def _select_bounds(costs, operation_count, region_count, max_region_work):
    scores = {0: (0, 0)}
    parents = {}
    for parts in range(1, region_count + 1):
        current = {}
        for end in range(parts, operation_count - (region_count - parts) + 1):
            for start, score in scores.items():
                cost = costs.get((start, end))
                if cost is None or (max_region_work is not None and cost["work_units"] > max_region_work):
                    continue
                work = cost["work_units"]
                traffic = cost["hbm_read_bytes"] + cost["hbm_write_bytes"]
                candidate = (score[0] + traffic, score[1] + work ** 2)
                if end not in current or candidate < current[end]:
                    current[end] = candidate
                    parents[parts, end] = start
        scores = current
    if operation_count not in scores:
        raise ValueError(f"No feasible partition into {region_count} regions with the given work limit")
    end = operation_count
    bounds = []
    for parts in range(region_count, 0, -1):
        start = parents[parts, end]
        bounds.append(slice(start, end))
        end = start
    return list(reversed(bounds))


def partition_model(baseline, output_path, region_count=None, *, max_region_work=None):
    if region_count is not None and region_count < 1:
        raise ValueError("region_count must be positive")
    if max_region_work is not None and max_region_work < 1:
        raise ValueError("max_region_work must be positive")
    with context(), ir.Location.unknown():
        module = ir.Module.parse(Path(baseline).read_text())
        module.operation.verify()
        functions = [o.operation for o in module.body.operations if o.operation.name == "func.func"]
        if len(functions) != 1 or len(functions[0].regions[0].blocks) != 1:
            raise ValueError("Stage 1 partitioning currently requires one single-block entry function")
        operations = [o.operation for o in functions[0].regions[0].blocks[0].operations]
        if not operations or operations[-1].name != "func.return":
            raise ValueError("Entry function must end in func.return")
        # Keep the leading constant pool fixed; partition the rest in SSA order.
        start = next((i for i, op in enumerate(operations) if op.name != "arith.constant"), 0)
        work = operations[start:-1]
        count = sum(op.name.startswith("linalg.") for op in work)
        if count == 0:
            raise ValueError("No Linalg computation found; refusing a substitute benchmark")
        requested = region_count if region_count is not None else min(8, count)
        if requested > count:
            raise ValueError(f"Cannot form {requested} regions from {count} Linalg operations")
        costs = _interval_costs(work, set(operations[-1].operands))
        bounds = _select_bounds(costs, len(work), requested, max_region_work)
        groups = [work[segment] for segment in bounds]
        symbols = {ir.StringAttr(f.attributes["sym_name"]).value for f in functions}
        regions = []
        original_ids = {op: key for key, op, _ in walk(module.operation)}
        group_ids = [[original_ids[op] for op in group] for group in groups]
        for i, (group, source_ids, segment) in enumerate(zip(groups, group_ids, bounds)):
            region_id = f"region_{i:03d}"
            symbol = f"agent_{region_id}"
            if symbol in symbols:
                raise ValueError(f"Symbol collision: {symbol}")
            info = _outline(module, group, region_id, symbol)
            info["source_operation_ids"] = source_ids
            info["partition_cost"] = costs[segment.start, segment.stop]
            regions.append(info)
        module.operation.verify()
        Path(output_path).write_text(canonical_text(module))
        read = sum(region["partition_cost"]["hbm_read_bytes"] for region in regions)
        write = sum(region["partition_cost"]["hbm_write_bytes"] for region in regions)
        return {"method": "topological_dynamic_programming_hbm",
                "regions": regions, "source_linalg_operations": count,
                "fixed_prefix_operations": start, "max_region_work": max_region_work,
                "estimated_hbm_traffic": {"read_bytes": read, "write_bytes": write,
                                          "total_bytes": read + write},
                "coverage": "All non-prefix entry operations except return are assigned exactly once"}


def scope_ids(text, region_id):
    with context():
        module = ir.Module.parse(text)
        function = region_function(module, region_id)
        root = next(key for key, op, _ in walk(module.operation) if op == function)
        return {key for key, _, _ in walk(module.operation) if key == root or key.startswith(root + "/")}


def scope_fingerprint(text, region_id):
    """Fingerprint everything except the permitted region body, plus its ABI."""
    with context():
        module = ir.Module.parse(text)
        function = region_function(module, region_id)
        signature = str(function.attributes["function_type"])
        names = [a if isinstance(a, str) else a.name for a in function.attributes]
        attrs = {name: str(function.attributes[name]) for name in names}
        function.erase()
        return {"outside_sha256": digest(canonical_text(module)),
                "signature": signature, "attributes": attrs}


def validate_scope(before, after, region_id):
    if scope_fingerprint(before, region_id) != scope_fingerprint(after, region_id):
        raise ValueError("Region isolation violated: outside IR or region interface changed")
