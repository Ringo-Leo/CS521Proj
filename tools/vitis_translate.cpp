// Minimal translation driver linking ShengYi Hung's emitter against local MLIR.
#include "circt/Support/Version.h"
#include "circt/Target/ExportVitisHLS.h"
#include "mlir/Tools/mlir-translate/MlirTranslateMain.h"

const char *circt::getCirctVersionComment() {
  return "// CIRCT Ringo-Leo/circt 43a6e66 (Vitis HLS emitter)\n";
}

int main(int argc, char **argv) {
  circt::ExportVitisHLS::registerExportVitisHLSTranslation();
  return mlir::failed(mlir::mlirTranslateMain(argc, argv, "CIRCT Vitis HLS"));
}
