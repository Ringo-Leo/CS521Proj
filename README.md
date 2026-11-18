# Agent-Guided MLIR Optimization for HLS Accelerators

This CS 521 prototype exports a statically shaped PyTorch model to MLIR, partitions the entry function, and uses regional agents to explore compiler transformations. The hardware design target is spatial mapping with dedicated region hardware and HBM-backed inter-region buffers. The implemented pipeline produces partitioned MLIR, regional candidates, and CPU numerical validation results. HLS code generation, FPGA synthesis, and global candidate selection remain future work.

## Setup

The environment uses Python 3.12. From this project directory:

```bash
python3.12 -m venv .venv
source .venv/bin/activate
python -m pip install 'torch==2.15.0+cpu' --index-url https://download.pytorch.org/whl/cpu
python -m pip install -r requirements.lock.txt
python -m pytest -q tests
```

An existing `.venv` can be activated directly. See `CS521_Proposal.pdf` for the original proposal.

## Run Stage 1

The default model is a Transformer Encoder with batch size 1, sequence length 32, and hidden width 128. This command runs one offline exploration step per region:

```bash
python main.py --agent demo --region-count 8 --max-region-work 2500000 \
  --branches 1 --max-steps 1 --workers 2 --output-dir outputs/hbm_demo
```

Use a fresh output directory for each run. `--region-count` specifies an exact region count. If omitted, the count is capped at eight and at the number of top-level Linalg operations. `--max-region-work` sets an optional bound on estimated work per region. `--workers` controls concurrent exploration independently of partition size.

Use `--agent llm --llm-model MODEL` with `OPENAI_API_KEY` for a live OpenAI-compatible endpoint. Set `OPENAI_BASE_URL` or pass `--base-url` to use another endpoint. The agent receives the operation graph, available passes, and validation feedback. It selects a registered pass, an operation in its region, and parameters. The offline agent makes scripted decisions for local testing.

Use `--model module:factory` to export another model. The factory returns an evaluation-mode model and a tuple of example inputs. To start from existing MLIR, use `--input-mlir PATH --reference PATH`. The partitioner expects a single-block entry function and statically sized values for cross-region traffic estimates. Custom passes can be registered with `--registry examples/passes.json`.

## Partitioning and validation

The partitioner groups consecutive operations by dynamic programming. Its primary objective is to minimize estimated HBM reads and writes for intermediate SSA values. A producer writes each crossing value once, and each consuming region reads it once. A lower sum of squared region work breaks traffic ties. Work is estimated from Linalg loop extents or static result sizes. Each region becomes a function with explicit inputs and outputs.

Each agent branch starts from the partitioned baseline and can change only its assigned region body. The compiler verifies every candidate and checks that the region signature and surrounding code are preserved. When a PyTorch reference is available, IREE compiles and runs the full model on the CPU and checks its outputs against the reference. HBM traffic and per-candidate hardware costs are analytical estimates.

| Output | Contents |
| --- | --- |
| `stage1/regions.json` | Region membership, interfaces, estimated work, and cross-region HBM traffic |
| `stage1/baseline.mlir` | Partitioned model |
| `stage1/candidates.json` | Candidate implementations and validation results |
| `stage1/report.json` | Run summary |
| `stage1/agents/` | Per-region decisions and compiler logs |
