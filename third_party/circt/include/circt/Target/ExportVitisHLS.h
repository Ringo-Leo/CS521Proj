//===- ExportVitisHLS.h - Vitis HLS C++ Exporter ----------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// Defines the interface to the Vitis HLS C++ emitter. The emitter translates
// untimed software-level IR (func, scf, affine, arith, memref) into
// synthesizable C++ accepted by AMD Vitis HLS.
//
//===----------------------------------------------------------------------===//

#ifndef CIRCT_TARGET_EXPORTVITISHLS_H
#define CIRCT_TARGET_EXPORTVITISHLS_H

#include "circt/Support/LLVM.h"

namespace circt {
namespace ExportVitisHLS {

/// Emit the given module as a single Vitis HLS C++ source file.
LogicalResult exportVitisHLS(ModuleOp module, llvm::raw_ostream &os);

void registerExportVitisHLSTranslation();

} // namespace ExportVitisHLS
} // namespace circt

#endif // CIRCT_TARGET_EXPORTVITISHLS_H
