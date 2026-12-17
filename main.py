"""Joint MLIR optimization of an eight-region Transformer encoder."""

import argparse
import os
import shutil
from pathlib import Path

import torch

from mlir_agent.agents import resolve_provider
from mlir_agent.driver import save_json
from mlir_agent.frontend import export_to_mlir
from mlir_agent.joint import compose, refine, regional
from mlir_agent.models import TransformerEncoder
from mlir_agent.regions import partition_model


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output-dir", type=Path, default=Path("outputs/run"))
    parser.add_argument("--workers", type=int, default=4)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument(
        "--synthesize", action="store_true", help="Synthesize recorded agent decisions"
    )
    modes.add_argument(
        "--live", action="store_true", help="Run a new paid LLM search and synthesis"
    )
    parser.add_argument(
        "--provider", choices=["openai", "anthropic"],
        help="LLM for --live (default: inferred from --model or the API key that is set)",
    )
    parser.add_argument(
        "--model", help="Model id for --live (default: gpt-6.3-astra or claude-opus-5-5)"
    )
    args = parser.parse_args()
    provider = resolve_provider(args.provider, args.model)
    # Keep both keys out of the environment inherited by worker subprocesses.
    keys = {p: os.environ.pop(v, None)
            for p, v in (("openai", "OPENAI_API_KEY"), ("anthropic", "ANTHROPIC_API_KEY"))}
    key = keys[provider]
    root = args.output_dir
    if args.workers < 1 or root.exists():
        parser.error("Choose a new output directory and a positive worker count")
    if (args.synthesize or args.live) and not shutil.which("vitis-run"):
        parser.error("Source Vitis settings64.sh first")
    if args.live and (not key or not Path("outputs/vitis-translate").is_file()):
        parser.error("Live search needs OPENAI_API_KEY or ANTHROPIC_API_KEY "
                     "(matching --provider) and the CIRCT emitter")
    archive = Path("results/joint")
    if not args.live and not (archive / "report.json").is_file():
        parser.error("Replay requires results/joint/report.json from this repository. "
                     "Use --live for a new search.")
    agent = dict(key=key if args.live else None, replay=None if args.live else archive)
    if args.live:
        agent.update(provider=provider, model=args.model)
    emitter = "outputs/vitis-translate" if args.live else archive
    reuse = [] if args.live or args.synthesize else None
    if reuse is None:
        print(
            "CPU replay. Timing and area use archived Vitis reports with matching C++ hashes.",
            flush=True,
        )
    source = root / "frontend"
    (source / "stage1").mkdir(parents=True)
    torch.manual_seed(0)
    torch.set_num_threads(1)
    model = TransformerEncoder().eval()
    path = export_to_mlir(model, (torch.randn(1, 32, 128),), source)
    regions = partition_model(
        path, source / "stage1/baseline.mlir", 8, max_region_work=2500000
    )
    save_json(source / "stage1/regions.json", regions)
    records = regional(source, root, args.workers, emitter, reuse, **agent)
    report = compose(source, root, records, emitter, reuse, args.workers, **agent)
    report = refine(source, root, report, emitter, reuse, args.workers, **agent)
    designs = report["designs"]
    cycles = designs[report["best"]]["cycles"]
    print(
        f"{cycles:,} cycles, {cycles * 5e-6:.2f} ms, {designs['baseline']['cycles'] / cycles:.2f}x"
    )


if __name__ == "__main__":
    main()
