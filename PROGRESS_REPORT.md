# CS 521 Project Progress Report

**Agent-Guided MLIR Optimization for HLS-Based ML Accelerators**  
ShengYi Hung and Weihang Long

## Motivation and architecture

Many machine learning models and FPGA boards are available, but mapping a model onto a particular FPGA as a dedicated accelerator is rarely straightforward. Designers have to decide which computations to group, how those groups exchange data, and how to fit the resulting design within the board's resource and memory limits.

FPGA accelerators can use temporal, spatial, or hybrid mappings. In a temporal mapping, multiple modules take turns using the same hardware unit. In a spatial mapping, modules have dedicated hardware units that can operate as pipeline stages when their data dependencies and interfaces permit. A hybrid mapping combines dedicated and shared units. We target spatial mapping because MLIR regions give us a natural starting point for generating dedicated hardware modules. Our design will pass intermediate tensors through fixed HBM buffer interfaces. Our research goal is to see whether general-purpose LLM agents can automatically optimize the model's MLIR and produce a spatial accelerator without manual tuning for each model or task-specific agent training.

## Proposed workflow

1. **Partition the model.** Export the model to MLIR and select a region count $N$ based on the available agent capacity. A dynamic-programming algorithm splits consecutive MLIR operations into $N$ regions, minimizing estimated HBM traffic between regions subject to a per-region work limit. The prototype exposes region count and agent concurrency separately so it can also queue region tasks.
2. **Explore local implementations.** Assign each region to an agent and provide a list of supported MLIR transformations, such as tiling and loop interchange. The agent selects the target operations, transformation sequence, and parameters. The framework applies those choices and checks that each accepted candidate preserves the model's output and its region interface.
3. **Lower, synthesize, and select.** Lower the candidates to HLS C/C++ and use Vitis HLS to estimate latency and resource use. An integer linear program (ILP) selects one compatible candidate per region under the FPGA resource budget. Assemble the selected candidates into a complete design and synthesize it to obtain whole-design feedback.
4. **Optimize across regions.** A single global agent takes the assembled design's MLIR and synthesis feedback and proposes transformations across region boundaries. For example, it can fuse two adjacent regions to eliminate an HBM round trip. We check the transformed model's output, then lower and synthesize the revised design to evaluate the change.

## Work completed

We built the first round of the multi-agent search framework and integrated the OpenAI API. In our current Transformer Encoder setup, each run assigns one agent to each of eight MLIR regions. The partitioner uses dynamic programming to split consecutive MLIR operations into eight regions. It chooses cuts that minimize estimated HBM traffic between regions while respecting a per-region work limit. Each agent searches for local optimizations by choosing from the supported MLIR transformations.

So far, we have checked the numerical correctness of transformed MLIR by running the full model on the CPU through IREE and comparing its outputs with PyTorch. These checks used candidates from the offline search, and we tested the API integration with a mock service. Lowering the optimized MLIR to HLS and running synthesis are the next steps.

## Plan for the rest of the semester

First, we will build the MLIR-to-HLS lowering path and synthesize a complete baseline design. Next, we will run live LLM exploration, synthesize the regional candidates, and use the ILP to select a complete design. After we assemble and synthesize the selected design, a single global agent will use its MLIR and synthesis feedback to optimize across region boundaries. For example, the agent can fuse adjacent regions to eliminate an HBM round trip. We will verify the revised model's outputs, lower and synthesize it again, and compare the baseline, ILP-selected design, and agent-refined design under the same hardware budget and external memory interfaces.
