"""Trusted pass registry. Agent output never supplies executable commands."""
from dataclasses import dataclass
import json
from pathlib import Path

from jsonschema import Draft202012Validator


def int_array(description):
    return {"type": "array", "minItems": 1, "maxItems": 16,
            "items": {"type": "integer", "minimum": 0, "maximum": 65536},
            "description": description}


def options(properties=None):
    properties = properties or {}
    return {"type": "object", "properties": properties, "required": list(properties),
            "additionalProperties": False}


@dataclass
class PassSpec:
    name: str
    description: str
    targets: list[str]
    options_schema: dict
    argv: list[str] | None = None
    timeout: int = 60

    def public(self):
        return {"name": self.name, "description": self.description,
                "targets": self.targets, "options_schema": self.options_schema}


class Registry:
    def __init__(self):
        self.specs = {}

    def register(self, spec):
        if not spec.name or spec.name in self.specs:
            raise ValueError(f"Duplicate or empty pass name: {spec.name}")
        Draft202012Validator.check_schema(spec.options_schema)
        if not spec.targets or spec.timeout <= 0:
            raise ValueError("Pass requires targets and a positive timeout")
        self.specs[spec.name] = spec

    def load_external(self, path):
        # This file is developer-controlled, not supplied by the agent.
        for item in json.loads(Path(path).read_text()):
            spec = PassSpec(**item)
            if not spec.argv or not all(isinstance(a, str) for a in spec.argv):
                raise ValueError("External pass requires an argv list")
            self.register(spec)

    def describe(self):
        return [s.public() for s in self.specs.values()]

    def validate(self, action, snapshot):
        if not isinstance(action, dict):
            raise ValueError("Action must be a JSON object")
        if action.get("stop") is True:
            if set(action) - {"stop", "reason"}:
                raise ValueError("Stop action only accepts stop/reason")
            return None
        if set(action) != {"pass", "target", "options"}:
            raise ValueError("Expected exactly pass, target, options")
        if not isinstance(action["pass"], str) or action["pass"] not in self.specs:
            raise ValueError("Unknown pass")
        spec = self.specs[action["pass"]]
        Draft202012Validator(spec.options_schema).validate(action["options"])
        target = next((o for o in snapshot["operations"] if o["id"] == action["target"]), None)
        if target is None:
            raise ValueError("Target does not exist in the current snapshot")
        if target["name"] not in spec.targets:
            raise ValueError(f"{spec.name} does not support {target['name']}")
        if spec.name == "tile":
            sizes = action["options"]["sizes"]
            if len(sizes) != len(target["loop_kinds"]) or not any(sizes):
                raise ValueError("sizes must match loop rank and include a positive tile size")
        if spec.name == "interchange":
            order = action["options"]["order"]
            kinds = target["loop_kinds"]
            if sorted(order) != list(range(len(kinds))):
                raise ValueError("order must be a permutation of the current loop dimensions")
            # Conservative example: only permute parallel iterators. Keep each reduction
            # iterator in its original position, avoiding reassociation of reductions.
            if any(k == "reduction" and order[i] != i for i, k in enumerate(kinds)):
                raise ValueError("Example interchange keeps reduction iterators fixed")
        return spec


def default_registry():
    registry = Registry()
    registry.register(PassSpec("tile", "Tile one Linalg op using scf.for. sizes match loop rank; 0 means untiled. Repeatable, including nested tiling.",
        ["linalg.matmul", "linalg.batch_matmul", "linalg.generic"],
        options({"sizes": int_array("Tile sizes in current iterator order")})))
    registry.register(PassSpec("generalize", "Convert one named matmul to linalg.generic, enabling interchange.",
        ["linalg.matmul", "linalg.batch_matmul"], options()))
    registry.register(PassSpec("interchange", "Reorder a linalg.generic's implicit iterators. Only parallel iterators may move; reduction positions remain fixed.",
        ["linalg.generic"], options({"order": int_array("Iterator permutation")})))
    for name in ("canonicalize", "cse"):
        registry.register(PassSpec(name, f"Run MLIR {name} on the entire module. Can be a no-op.",
            ["builtin.module", "func.func"], options()))
    return registry
