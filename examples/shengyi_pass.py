"""External Python pass adapter example. Replace the implementation with yours.

The driver provides a verified input module and an action referencing that exact
snapshot. This example delegates to the real built-in MLIR tiling implementation.
It is an integration example, not Shengyi's optimization algorithm.
"""
import json
from pathlib import Path
import sys

from mlir_agent.worker import apply_builtin


if __name__ == "__main__":
    input_path, output_path, action_path = sys.argv[1:]
    action = json.loads(Path(action_path).read_text())
    action["pass"] = "tile"
    apply_builtin(input_path, output_path, action)
