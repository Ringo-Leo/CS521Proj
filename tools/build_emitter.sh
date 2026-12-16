#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=${LLVM_BUILD:-"$HOME/llvm-project/build"}
src=${CIRCT_SRC:-third_party/circt}
mkdir -p outputs
llvm=${LLVM_SRC:-"$build/../llvm"}
"$build/bin/clang++" $("$build/bin/llvm-config" --cxxflags) -std=c++17 -O1 \
    -I"$src/include" -I"$build/tools/mlir/include" -I"$llvm/../mlir/include" \
    tools/vitis_translate.cpp "$src/lib/Target/ExportVitisHLS/ExportVitisHLS.cpp" \
    -fuse-ld=lld -L"$build/lib" -Wl,--start-group \
    "$build"/lib/libMLIR*.a $("$build/bin/llvm-config" --ldflags --libs --system-libs) \
    -Wl,--end-group -o outputs/vitis-translate
