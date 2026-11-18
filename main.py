"""Run the whole-model frontend and the agent-directed MLIR pass loop."""
import argparse
from datetime import datetime
from importlib import import_module
from pathlib import Path

import torch

from mlir_agent.agents import OpenAIAgent, RegionDemoAgent
from mlir_agent.frontend import export_to_mlir
from mlir_agent.models import TransformerEncoder
from mlir_agent.passes import default_registry
from mlir_agent.stage1 import run_stage1


def positive_int(value):
    number = int(value)
    if number <= 0:
        raise argparse.ArgumentTypeError("must be a positive integer")
    return number


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", default="transformer_encoder",
                        help="transformer_encoder or trusted Python module:factory returning (eval_model, input_tuple)")
    parser.add_argument("--input-mlir", type=Path, help="Start from an existing module instead of exporting PyTorch")
    parser.add_argument("--agent", choices=["demo", "llm"], default="demo")
    parser.add_argument("--region-count", type=positive_int,
                        help="Exact region count (default: up to 8, bounded by the number of Linalg operations)")
    parser.add_argument("--max-region-work", type=positive_int,
                        help="Upper bound on estimated work units per region")
    parser.add_argument("--branches", type=positive_int, default=2)
    parser.add_argument("--workers", type=positive_int, default=2)
    parser.add_argument("--numerical-validation", choices=["auto", "iree", "off"], default="auto")
    parser.add_argument("--reference", type=Path, help="Saved PyTorch reference.pt for --input-mlir")
    parser.add_argument("--validation-samples", type=positive_int, default=3,
                        help="PyTorch reference cases; use 1 for models requiring specially constrained inputs")
    parser.add_argument("--assumed-lanes", type=positive_int, default=1, help="Fixed lanes for analytical cost proxy")
    parser.add_argument("--llm-model", default="gpt-4.1-mini")
    parser.add_argument("--base-url", help="OpenAI-compatible API base URL; defaults to OPENAI_BASE_URL")
    parser.add_argument("--registry", type=Path, help="Trusted external pass registry JSON")
    parser.add_argument("--max-steps", type=positive_int, default=4)
    parser.add_argument("--output-dir", type=Path,
                        default=Path("outputs") / datetime.now().strftime("run_%Y%m%d_%H%M%S_%f"))
    parser.add_argument("--seed", type=int, default=0)
    args = parser.parse_args()
    if args.output_dir.exists() and any(args.output_dir.iterdir()):
        parser.error("--output-dir must be empty or new to preserve previous artifacts")
    torch.manual_seed(args.seed)
    torch.set_num_threads(1)
    registry = default_registry()
    if args.registry:
        registry.load_external(args.registry)
    if args.input_mlir:
        baseline = args.input_mlir.resolve()
    else:
        if args.model == "transformer_encoder":
            model, inputs = TransformerEncoder().eval(), (torch.randn(1, 32, 128),)
        else:
            module_name, factory_name = args.model.rsplit(":", 1)
            model, inputs = getattr(import_module(module_name), factory_name)()
        baseline = export_to_mlir(model, inputs, args.output_dir, args.validation_samples)
    def factory(region_id, branch):
        return RegionDemoAgent() if args.agent == "demo" else OpenAIAgent(args.llm_model, args.base_url)

    reference = args.reference if args.input_mlir else args.output_dir / "reference.pt"
    result = run_stage1(
        baseline, factory, registry, args.output_dir, region_count=args.region_count,
        max_region_work=args.max_region_work, branches=args.branches,
        max_steps=args.max_steps, workers=args.workers, reference=reference,
        numerical_validation=args.numerical_validation, assumed_lanes=args.assumed_lanes,
    )
    print(f"Stage 1: regions={result['regions']}; transformed candidates={result['transformed_candidates']}")
    print(f"Numerically checked candidates={result['numerically_checked_candidates']}; failures={result['failed_attempts']}")
    print(f"Candidates: {result['candidate_database']}")


if __name__ == "__main__":
    main()
