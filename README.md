# CS 521 — Agent-guided MLIR optimization for HLS
ShengYi Hung and Weihang Long

We optimize a Transformer encoder for the U55C. The agent proposes complete MLIR strategies per region. An ILP selects one strategy per region, then the agent picks function pairs to fuse. It chooses which shared buffers to keep on chip, can request BRAM or URAM, and selects a final design using Vitis results.

The repository includes the replay archive in `results/joint/`: the recorded Astra (`gpt-6.3-astra`) decisions, their requests and responses, and the Vitis reports they produced. CPU replay, report checks and `--synthesize` use it directly. A fresh `--live` run does not need it.

## Check the report

Run `python3 tools/check_results.py` from the project root. Only Python 3.12 is needed. It checks the Vitis XML, enumerates the regional combinations and verifies the whole-encoder results. The fastest design takes 5,800,124 cycles at a 5 ns target (29.00 ms, 13.70×). These are synthesis estimates.

## Install and run

We used Linux x86-64, g++ and Python 3.12 with venv. No API key or Vitis is needed.

```bash
python3.12 -m venv .venv
source .venv/bin/activate
python -m pip install 'torch==2.15.0+cpu' --index-url https://download.pytorch.org/whl/cpu
python -m pip install -r requirements.lock.txt
python -m pytest -q
python main.py  # CPU replay of results/joint/
```

Tests that need the compiled emitter skip when it is unavailable.

CPU replay exports PyTorch, replays the saved agent decisions, checks IREE and host C++ outputs and uses archived Vitis measurements after checking source hashes. The first proposal for region 002 is expected to fail IREE compilation. The search continues with the next proposal.

See `outputs/run/candidates.json` for the strategies, `report.json` in the same directory for the final selection, and `storage_2/loops.mlir` for the final buffer placement. The recorded agent decisions are in `results/joint/fusion_agent_*/`, `storage_agent_*/` and `final_agent/`. Use a new output directory for each run.

## Rerun synthesis

Install Vitis 2025.2 with U55C support. The recorded plans use cached CIRCT helpers and need no key.

```bash
source /tools/Xilinx/2025.2/Vitis/settings64.sh
source .venv/bin/activate
python main.py --synthesize --output-dir outputs/hls
```

## Live search

The build uses [ShengYi Hung’s CIRCT emitter](https://github.com/Ringo-Leo/circt/commit/43a6e66ad08ec74c2276d223cb188d3aff86ae7f) from `third_party/circt/`.

For a new paid search, set `OPENAI_API_KEY` (Astra, the default) or `ANTHROPIC_API_KEY` (Claude, `claude-opus-5-5` by default), and install LLD and [LLVM/MLIR](https://github.com/llvm/llvm-project/commit/a22291abb68744cb0b70978eb506a7c5592a3309) with Clang and static MLIR libraries. Adjust paths as needed. New decisions can vary. A live run writes its own requests, responses and Vitis reports to its output directory; `results/joint/` is never modified.

```bash
export LLVM_BUILD="$HOME/llvm-project/build"
bash tools/build_emitter.sh
bash tools/test_emitter.sh
python main.py --live --output-dir outputs/live
```

With only `ANTHROPIC_API_KEY` set, `--live` uses Claude. To pick explicitly, pass `--provider openai|anthropic`, and `--model` to override the model, e.g.:

```bash
python main.py --live --provider anthropic --model claude-sonnet-5-5 --output-dir outputs/live-claude
```

Claude requests use effort `high` and turn on Anthropic's server-side refusal fallback for models that support it.

We used Codex to help implement and debug the code, and draft documentation.
