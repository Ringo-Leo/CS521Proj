#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=${LLVM_BUILD:-"$HOME/llvm-project/build"}
src=${CIRCT_SRC:-third_party/circt}
for test in "$src"/test/Target/ExportVitisHLS/*.mlir; do
    if [[ $test == */errors.mlir ]]; then
        outputs/vitis-translate "$test" --export-vitis-hls --split-input-file --verify-diagnostics >/dev/null
    else
        outputs/vitis-translate "$test" --export-vitis-hls | "$build/bin/FileCheck" "$test"
    fi
    echo "PASS $test"
done
