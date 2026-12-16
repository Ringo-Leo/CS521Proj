"""Assemble isolated Stage 1 regions and fuse adjacent producers and consumers."""

import itertools
from pathlib import Path

from torch_mlir import ir

from .ir_utils import canonical_text, context, digest
from .regions import _outline, _value_bytes, region_function, validate_scope


def checked_source(baseline, record):
    text = Path(record["mlir_path"]).read_text()
    if not (
        record["eligible_for_selection"]
        and record["valid"]
        and record["mlir_verified"]
        and record["numerical_validation"]["status"] == "passed"
        and digest(text) == record["sha256"]
    ):
        raise ValueError(f"Unverified candidate {record['candidate_id']}")
    validate_scope(baseline, text, record["region_id"])
    return text


def assemble(baseline, selected):
    with context():
        module = ir.Module.parse(baseline)
        expected = {
            f.attributes["agent.region_id"].value
            for f in module.body.operations
            if "agent.region_id" in f.attributes
        }
        if len(selected) != len(expected) or {r["region_id"] for r in selected} != expected:
            raise ValueError("Expected one implementation per region")
        for record in selected:
            if not record["transformations"]:
                continue
            source = ir.Module.parse(checked_source(baseline, record))
            rid = record["region_id"]
            old = region_function(module, rid)
            region_function(source, rid).clone(ip=ir.InsertionPoint(old))
            old.erase()
        module.operation.verify()
        return canonical_text(module)


def _calls(module):
    main = next(fn for fn in module.body.operations if fn.attributes["sym_name"].value == "main")
    return [
        op.operation for op in main.regions[0].blocks[0].operations if op.operation.name == "func.call"
    ]


def proposals(text):
    """Count saved reads, plus writes where all users are inside the pair."""
    with context():
        module = ir.Module.parse(text)
        calls = _calls(module)
        result = []
        for left, right in itertools.pairwise(calls):
            saved = sum(
                _value_bytes(v) * (1 + int(all(u.owner == right for u in v.uses)))
                for v in left.results
                if v in right.operands
            )
            if saved:
                result.append(
                    {"pair": [c.attributes["callee"].value for c in (left, right)], "saved_bytes": saved}
                )
        return sorted(result, key=lambda x: -x["saved_bytes"])


def fuse(text, pair):
    with context(), ir.Location.unknown():
        module = ir.Module.parse(text)
        calls = _calls(module)
        names = [c.attributes["callee"].value for c in calls]
        start = names.index(pair[0])
        if names[start : start + 2] != list(pair):
            raise ValueError("Fusion requires consecutive region calls")
        members = []
        for call, symbol in zip(calls[start : start + 2], pair):
            fn = region_function(module, symbol.removeprefix("agent_"))
            block = fn.regions[0].blocks[0]
            for arg, value in zip(block.arguments, call.operands, strict=True):
                arg.replace_all_uses_with(value)
            *body, ret = [op.operation for op in block.operations]
            for old, new in zip(call.results, ret.operands, strict=True):
                old.replace_all_uses_with(new)
            for op in body:
                op.move_before(call)
            members.extend(body)
            call.erase()
            fn.erase()
        rid = "_".join(s.removeprefix("agent_") for s in pair)
        _outline(module, members, rid, "agent_" + rid)
        module.operation.verify()
        return canonical_text(module)
