//===- ExportVitisHLS.cpp - Vitis HLS C++ Emitter -------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This is the main Vitis HLS C++ emitter implementation. It translates the
// func, scf, affine, arith, and memref dialects into C++ that can be
// synthesized by AMD Vitis HLS.
//
// Signless integers are emitted as `ap_uint<N>` (`bool` for i1), and
// operations that interpret their operands as signed reinterpret them as
// `ap_int<N>`. Signed and unsigned integers are emitted as `ap_int<N>` and
// `ap_uint<N>`. The `index` type is emitted as `int`, and f16 as `half`.
//
// Memrefs are emitted as C arrays. Function arguments may have a dynamically
// sized leading dimension, which is emitted as an unsized array dimension.
// `memref.global` is emitted as a global array.
//
// Functions with multiple results return them through trailing reference
// parameters.
//
// Vitis HLS pragmas are carried by discardable `vitis_hls.*` attributes:
//
// - `vitis_hls.pipeline` on `func.func`, `scf.for`, `scf.while`, and
//   `affine.for`
// - `vitis_hls.unroll` on `scf.for`, `scf.while`, and `affine.for`
// - `vitis_hls.interface` on `func.func` arguments, on results of `func.func`
//   with multiple results, and on `func.func` itself for the `return` port
// - `vitis_hls.array_partition` on memref `func.func` arguments,
//   `memref.alloc`, and `memref.alloca`
//
// Each attribute is either a unit attribute or a dictionary of pragma options,
// which are emitted verbatim as `key=value` (or `key` for unit options).
// `vitis_hls.interface` requires a `mode` option. `vitis_hls.array_partition`
// may also be an array of dictionaries, emitting one pragma per element.
//
//===----------------------------------------------------------------------===//

#include "circt/Target/ExportVitisHLS.h"
#include "circt/Support/Namespace.h"
#include "circt/Support/Version.h"
#include "mlir/Dialect/Affine/IR/AffineOps.h"
#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/Dialect/ControlFlow/IR/ControlFlow.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "mlir/Dialect/MemRef/IR/MemRef.h"
#include "mlir/Dialect/SCF/IR/SCF.h"
#include "mlir/IR/BuiltinOps.h"
#include "mlir/IR/IntegerSet.h"
#include "mlir/Support/IndentedOstream.h"
#include "mlir/Tools/mlir-translate/Translation.h"
#include "llvm/ADT/StringExtras.h"
#include "llvm/ADT/StringSet.h"
#include "llvm/ADT/TypeSwitch.h"

using namespace mlir;
using namespace circt;
using namespace circt::ExportVitisHLS;

#define DEBUG_TYPE "export-vitis-hls"

/// The `index` type is emitted as a C++ `int`, which Vitis HLS treats as a
/// 32-bit signed integer.
static constexpr unsigned indexBitWidth = 32;

/// Prefix and names of the attributes carrying Vitis HLS pragmas.
static constexpr StringLiteral pragmaAttrPrefix = "vitis_hls.";
static constexpr StringLiteral pipelineAttrName = "vitis_hls.pipeline";
static constexpr StringLiteral unrollAttrName = "vitis_hls.unroll";
static constexpr StringLiteral interfaceAttrName = "vitis_hls.interface";
static constexpr StringLiteral arrayPartitionAttrName =
    "vitis_hls.array_partition";

/// Helper functions implementing affine operations whose semantics differ from
/// the corresponding C++ operators. They are emitted on demand.
static const struct {
  StringLiteral name;
  StringLiteral definition;
} affineHelpers[] = {
    {"affine_floordiv", "static inline int affine_floordiv(int a, int b) {\n"
                        "  return a / b - (a % b != 0 && (a < 0) != (b < 0));\n"
                        "}\n"},
    {"affine_ceildiv", "static inline int affine_ceildiv(int a, int b) {\n"
                       "  return a / b + (a % b != 0 && (a < 0) == (b < 0));\n"
                       "}\n"},
    {"affine_mod", "static inline int affine_mod(int a, int b) {\n"
                   "  int r = a % b;\n"
                   "  return r < 0 ? r + b : r;\n"
                   "}\n"},
    {"affine_min", "static inline int affine_min(int a, int b) {\n"
                   "  return a < b ? a : b;\n"
                   "}\n"},
    {"affine_max", "static inline int affine_max(int a, int b) {\n"
                   "  return a > b ? a : b;\n"
                   "}\n"},
};

/// C++ keywords and identifiers used by the emitted code, which must not be
/// used as names.
static const char *const reservedNames[] = {"alignas",
                                            "alignof",
                                            "and",
                                            "and_eq",
                                            "asm",
                                            "auto",
                                            "bitand",
                                            "bitor",
                                            "bool",
                                            "break",
                                            "case",
                                            "catch",
                                            "char",
                                            "char16_t",
                                            "char32_t",
                                            "char8_t",
                                            "class",
                                            "co_await",
                                            "co_return",
                                            "co_yield",
                                            "compl",
                                            "concept",
                                            "const",
                                            "const_cast",
                                            "consteval",
                                            "constexpr",
                                            "constinit",
                                            "continue",
                                            "decltype",
                                            "default",
                                            "delete",
                                            "do",
                                            "double",
                                            "dynamic_cast",
                                            "else",
                                            "enum",
                                            "explicit",
                                            "export",
                                            "extern",
                                            "false",
                                            "float",
                                            "for",
                                            "friend",
                                            "goto",
                                            "if",
                                            "inline",
                                            "int",
                                            "long",
                                            "mutable",
                                            "namespace",
                                            "new",
                                            "noexcept",
                                            "not",
                                            "not_eq",
                                            "nullptr",
                                            "operator",
                                            "or",
                                            "or_eq",
                                            "private",
                                            "protected",
                                            "public",
                                            "register",
                                            "reinterpret_cast",
                                            "requires",
                                            "return",
                                            "short",
                                            "signed",
                                            "sizeof",
                                            "static",
                                            "static_assert",
                                            "static_cast",
                                            "struct",
                                            "switch",
                                            "template",
                                            "this",
                                            "thread_local",
                                            "throw",
                                            "true",
                                            "try",
                                            "typedef",
                                            "typeid",
                                            "typename",
                                            "union",
                                            "unsigned",
                                            "using",
                                            "virtual",
                                            "void",
                                            "volatile",
                                            "wchar_t",
                                            "while",
                                            "xor",
                                            "xor_eq",
                                            "ap_int",
                                            "ap_uint",
                                            "half",
                                            "hls",
                                            "std",
                                            "affine_floordiv",
                                            "affine_ceildiv",
                                            "affine_mod",
                                            "affine_min",
                                            "affine_max"};

/// Turn `name` into a valid C++ identifier.
static std::string legalizeName(StringRef name) {
  std::string result;
  for (char c : name)
    result.push_back(llvm::isAlnum(c) || c == '_' ? c : '_');
  if (result.empty() || llvm::isDigit(result.front()))
    result.insert(result.begin(), '_');
  return result;
}

/// Return true if `str` can be emitted as a pragma option key or value.
static bool isPragmaToken(StringRef str) {
  return !str.empty() &&
         llvm::all_of(str, [](char c) { return llvm::isAlnum(c) || c == '_'; });
}

/// Check that the only pragma attributes in `attrs` are the ones in `allowed`.
template <typename AttrRange>
static LogicalResult verifyPragmaAttrs(Location loc, AttrRange &&attrs,
                                       ArrayRef<StringRef> allowed,
                                       const Twine &where) {
  for (NamedAttribute attr : attrs) {
    StringRef name = attr.getName().getValue();
    if (name.starts_with(pragmaAttrPrefix) &&
        !llvm::is_contained(allowed, name))
      return emitError(loc) << "pragma attribute '" << name
                            << "' is not supported on " << where;
  }
  return success();
}

/// Return the bit width of an integer or index type.
static unsigned getIntWidth(Type type) {
  if (type.isIndex())
    return indexBitWidth;
  return type.getIntOrFloatBitWidth();
}

//===----------------------------------------------------------------------===//
// VitisHLSEmitter
//===----------------------------------------------------------------------===//

namespace {
class VitisHLSEmitter {
public:
  /// Emit the body of the output file. Includes and helpers required by the
  /// body are emitted separately by `emitPrologue`.
  LogicalResult emitModule(ModuleOp module);
  void emitPrologue(raw_ostream &out);

  std::string body;

private:
  // Names.
  void resetLocalNames();
  StringRef newLocalName();
  StringRef addName(Value value);
  StringRef getName(Value value) const;

  // Types and declarations.
  FailureOr<std::string> getScalarType(Location loc, Type type);
  FailureOr<std::string> getArrayPointerType(Location loc, MemRefType type);
  LogicalResult emitDecl(Location loc, Type type, StringRef name,
                         bool isArgument = false);

  // Expressions.
  std::string getSigned(Value value);
  std::string getUnsigned(Value value);
  FailureOr<std::string> getIntCast(Location loc, Value value, Type dstType,
                                    bool isSigned);
  std::string getFloatLiteral(APFloat value, Type type);
  FailureOr<std::string> getLiteral(Location loc, Attribute attr, Type type);
  std::string getAccess(Value memref, ArrayRef<std::string> indices);
  std::string getAccess(Value memref, ValueRange indices);
  std::string getAffineExpr(AffineExpr expr, unsigned numDims,
                            ValueRange operands);
  SmallVector<std::string> getAffineMapExprs(AffineMap map,
                                             ValueRange operands);
  std::string getAffineMinMax(AffineMap map, ValueRange operands, bool isMax);

  // Pragmas.
  FailureOr<std::string> getPragmaOptions(Location loc, StringRef attrName,
                                          Attribute attr,
                                          ArrayRef<StringRef> exclude = {},
                                          ArrayRef<StringRef> leading = {});
  LogicalResult emitPragma(Location loc, StringRef pragma, Attribute attr,
                           StringRef attrName);
  LogicalResult emitInterfacePragma(Location loc, Attribute attr,
                                    StringRef port);
  LogicalResult emitArrayPartitionPragmas(Location loc, Attribute attr,
                                          StringRef variable, Type type);
  LogicalResult emitLoopPragmas(Operation *op);

  // Statements.
  LogicalResult emitAssign(Operation *op, const Twine &expr);
  LogicalResult emitBinary(Operation *op, StringRef opStr, const Twine &lhs,
                           const Twine &rhs);
  LogicalResult emitAssignments(Location loc, ArrayRef<StringRef> targets,
                                ValueRange sources, ValueRange loopCarried);
  LogicalResult emitLoopCarried(Location loc, ValueRange results,
                                ValueRange inits, ValueRange iterArgs,
                                SmallVectorImpl<StringRef> &vars);
  LogicalResult emitLoopBody(Operation *op, Block &body,
                             ArrayRef<StringRef> vars, ValueRange iterArgs);
  LogicalResult emitIf(Operation *op, StringRef cond, Block *thenBlock,
                       Block *elseBlock);
  LogicalResult emitSignature(func::FuncOp op);
  LogicalResult emitFunc(func::FuncOp op);
  LogicalResult emitGlobal(memref::GlobalOp op);
  LogicalResult emitBlock(Block &block);
  LogicalResult emitOp(Operation *op);
  LogicalResult emitOp(func::CallOp op);
  LogicalResult emitOp(func::ReturnOp op);
  LogicalResult emitOp(scf::ForOp op);
  LogicalResult emitOp(scf::IfOp op);
  LogicalResult emitOp(scf::WhileOp op);
  LogicalResult emitOp(affine::AffineForOp op);
  LogicalResult emitOp(affine::AffineIfOp op);
  LogicalResult emitOp(arith::ConstantOp op);
  LogicalResult emitOp(arith::CmpIOp op);
  LogicalResult emitOp(arith::CmpFOp op);

  llvm::raw_string_ostream bodyStream{body};
  mlir::raw_indented_ostream os{bodyStream};

  /// Names visible in every function: reserved names and symbol names.
  Namespace globalNames;
  /// Names used in the function currently being emitted.
  Namespace localNames;
  unsigned nextValueId = 0;
  DenseMap<StringAttr, StringRef> symbolNames;
  DenseMap<Value, StringRef> valueNames;
  /// The reference parameters of the current function holding its results, if
  /// it has multiple results.
  SmallVector<StringRef> resultNames;

  /// Constant globals, and the memref values referring to them in the current
  /// function. These are emitted as `const` arrays.
  DenseSet<StringAttr> constantGlobals;
  DenseSet<Value> constantMemrefs;

  /// Whether the body uses `half` or `std::numeric_limits`.
  bool needsHalf = false;
  bool needsLimits = false;
  /// The affine helper functions used by the body.
  llvm::StringSet<> usedHelpers;
};
} // namespace

void VitisHLSEmitter::resetLocalNames() {
  localNames = globalNames;
  nextValueId = 0;
  valueNames.clear();
  resultNames.clear();
  constantMemrefs.clear();
}

StringRef VitisHLSEmitter::newLocalName() {
  return localNames.newName("v" + Twine(nextValueId++));
}

StringRef VitisHLSEmitter::addName(Value value) {
  StringRef name = newLocalName();
  valueNames[value] = name;
  return name;
}

StringRef VitisHLSEmitter::getName(Value value) const {
  StringRef name = valueNames.lookup(value);
  assert(!name.empty() && "value used before it was emitted");
  return name;
}

//===----------------------------------------------------------------------===//
// Types and Declarations
//===----------------------------------------------------------------------===//

/// Return the C++ spelling of a scalar type, or emit an error if `type` cannot
/// be represented.
FailureOr<std::string> VitisHLSEmitter::getScalarType(Location loc, Type type) {
  if (type.isIndex())
    return std::string("int");
  if (auto intType = dyn_cast<IntegerType>(type)) {
    unsigned width = intType.getWidth();
    if (intType.isSignless() && width == 1)
      return std::string("bool");
    StringRef apType = intType.isSigned() ? "ap_int" : "ap_uint";
    return (apType + "<" + Twine(width) + ">").str();
  }
  if (type.isF16()) {
    needsHalf = true;
    return std::string("half");
  }
  if (type.isF32())
    return std::string("float");
  if (type.isF64())
    return std::string("double");
  return emitError(loc) << "type " << type
                        << " cannot be emitted to Vitis HLS C++";
}

/// Return the pointer type a memref array decays to, such as `T (*)[8]` for
/// `memref<4x8xT>`.
FailureOr<std::string> VitisHLSEmitter::getArrayPointerType(Location loc,
                                                            MemRefType type) {
  auto elementType = getScalarType(loc, type.getElementType());
  if (failed(elementType))
    return failure();
  if (type.getRank() <= 1)
    return *elementType + " *";
  std::string result = *elementType + " (*)";
  for (int64_t dim : type.getShape().drop_front())
    result += "[" + llvm::itostr(dim) + "]";
  return result;
}

/// Emit a declaration of a variable `name` of the given type, without a
/// trailing semicolon. Memrefs are declared as C arrays. If `isArgument` is
/// set, the leading dimension may be dynamic and is emitted as `[]`.
LogicalResult VitisHLSEmitter::emitDecl(Location loc, Type type, StringRef name,
                                        bool isArgument) {
  auto memrefType = dyn_cast<MemRefType>(type);
  if (!memrefType) {
    auto typeName = getScalarType(loc, type);
    if (failed(typeName))
      return failure();
    os << *typeName << " " << name;
    return success();
  }

  if (!memrefType.getLayout().isIdentity())
    return emitError(loc) << "memref " << type
                          << " with non-identity layout cannot be emitted to "
                             "Vitis HLS C++";
  ArrayRef<int64_t> shape = memrefType.getShape();
  if (llvm::is_contained(shape, 0))
    return emitError(loc) << "zero-sized memref " << type
                          << " cannot be emitted to Vitis HLS C++";
  if (!shape.empty() && llvm::any_of(shape.drop_front(), ShapedType::isDynamic))
    return emitError(loc) << "memref " << type
                          << " with dynamically sized non-leading dimensions "
                             "cannot be emitted to Vitis HLS C++";
  if (!shape.empty() && ShapedType::isDynamic(shape.front()) && !isArgument)
    return emitError(loc) << "dynamically sized memref " << type
                          << " cannot be allocated in Vitis HLS C++, which "
                             "requires memories to have a static size";

  auto elementType = getScalarType(loc, memrefType.getElementType());
  if (failed(elementType))
    return failure();
  os << *elementType << " " << name;
  if (shape.empty())
    os << "[1]";
  for (int64_t dim : shape) {
    if (ShapedType::isDynamic(dim))
      os << "[]";
    else
      os << "[" << dim << "]";
  }
  return success();
}

//===----------------------------------------------------------------------===//
// Expressions
//===----------------------------------------------------------------------===//

/// Return `value` reinterpreted as a signed integer.
std::string VitisHLSEmitter::getSigned(Value value) {
  if (value.getType().isIndex())
    return getName(value).str();
  return ("ap_int<" + Twine(getIntWidth(value.getType())) + ">(" +
          getName(value) + ")")
      .str();
}

/// Return `value` reinterpreted as an unsigned integer.
std::string VitisHLSEmitter::getUnsigned(Value value) {
  if (value.getType().isIndex())
    return ("ap_uint<" + Twine(indexBitWidth) + ">(" + getName(value) + ")")
        .str();
  return getName(value).str();
}

/// Return an expression converting the integer `value` to the integer type
/// `dstType`, truncating or extending it as needed.
FailureOr<std::string> VitisHLSEmitter::getIntCast(Location loc, Value value,
                                                   Type dstType,
                                                   bool isSigned) {
  unsigned srcWidth = getIntWidth(value.getType());
  unsigned dstWidth = getIntWidth(dstType);
  // Truncation to i1 keeps the lowest bit, rather than comparing to zero.
  if (dstWidth == 1)
    return ("bool(" + getName(value) + " & 1)").str();
  auto dstTypeName = getScalarType(loc, dstType);
  if (failed(dstTypeName))
    return failure();
  std::string src = getName(value).str();
  if (dstWidth > srcWidth)
    src = isSigned ? getSigned(value) : getUnsigned(value);
  return *dstTypeName + "(" + src + ")";
}

/// Return a C++ literal for a floating-point constant of the given type.
std::string VitisHLSEmitter::getFloatLiteral(APFloat value, Type type) {
  // Half-precision values are constructed from an exactly equal float.
  if (type.isF16()) {
    needsHalf = true;
    bool losesInfo;
    value.convert(APFloat::IEEEsingle(), APFloat::rmNearestTiesToEven,
                  &losesInfo);
    return "half(" +
           getFloatLiteral(value, Float32Type::get(type.getContext())) + ")";
  }

  bool isF32 = type.isF32();
  StringRef typeName = isF32 ? "float" : "double";
  if (value.isNaN() || value.isInfinity()) {
    needsLimits = true;
    std::string limits = ("std::numeric_limits<" + typeName + ">::").str();
    if (value.isNaN())
      return limits + "quiet_NaN()";
    return (value.isNegative() ? "-" : "") + limits + "infinity()";
  }

  // Use the fewest significant digits that round-trip. 9 and 17 digits always
  // suffice for f32 and f64, respectively.
  SmallString<32> str;
  for (unsigned digits = 1, maxDigits = isF32 ? 9 : 17; digits <= maxDigits;
       ++digits) {
    str.clear();
    value.toString(str, digits);
    APFloat parsed(value.getSemantics());
    auto status = parsed.convertFromString(str, APFloat::rmNearestTiesToEven);
    if (!status) {
      llvm::consumeError(status.takeError());
      continue;
    }
    if (parsed.bitwiseIsEqual(value))
      break;
  }
  if (StringRef(str).find_first_of(".eE") == StringRef::npos)
    str += ".0";
  if (isF32)
    str += "f";
  return std::string(str);
}

/// Return a C++ literal for an integer or floating-point constant.
FailureOr<std::string> VitisHLSEmitter::getLiteral(Location loc, Attribute attr,
                                                   Type type) {
  if (auto floatAttr = dyn_cast<FloatAttr>(attr)) {
    if (!type.isF16() && !type.isF32() && !type.isF64())
      return emitError(loc) << "constant of type " << type
                            << " cannot be emitted to Vitis HLS C++";
    return getFloatLiteral(floatAttr.getValue(), type);
  }

  auto intAttr = dyn_cast<IntegerAttr>(attr);
  if (!intAttr)
    return emitError(loc) << "constant " << attr
                          << " cannot be emitted to Vitis HLS C++";
  const APInt &value = intAttr.getValue();
  if (type.isIndex())
    return llvm::itostr(intAttr.getInt());
  if (type.isSignlessInteger(1))
    return std::string(value.isOne() ? "true" : "false");

  bool isSigned = type.isSignedInteger();
  if (value.getBitWidth() <= 64) {
    if (!isSigned) {
      uint64_t literal = value.getZExtValue();
      return llvm::utostr(literal) + (literal > INT32_MAX ? "ull" : "");
    }
    int64_t literal = value.getSExtValue();
    // The most negative value cannot be written as a negated literal.
    if (literal == INT64_MIN)
      return std::string("(-9223372036854775807ll - 1)");
    if (literal < INT32_MIN || literal > INT32_MAX)
      return llvm::itostr(literal) + "ll";
    return llvm::itostr(literal);
  }

  // Wider constants are constructed from a string.
  auto typeName = getScalarType(loc, type);
  if (failed(typeName))
    return failure();
  SmallString<40> str;
  if (isSigned)
    value.toStringSigned(str, 10);
  else
    value.toStringUnsigned(str, 10);
  return (*typeName + "(\"" + str + "\", 10)").str();
}

/// Return the C++ expression for an element of a memref.
std::string VitisHLSEmitter::getAccess(Value memref,
                                       ArrayRef<std::string> indices) {
  std::string result = getName(memref).str();
  if (indices.empty())
    result += "[0]";
  for (const std::string &index : indices)
    result += "[" + index + "]";
  return result;
}

std::string VitisHLSEmitter::getAccess(Value memref, ValueRange indices) {
  SmallVector<std::string> names;
  for (Value index : indices)
    names.push_back(getName(index).str());
  return getAccess(memref, names);
}

/// Return a C++ expression for an affine expression. Dimension `i` refers to
/// `operands[i]`, and symbol `i` to `operands[numDims + i]`.
std::string VitisHLSEmitter::getAffineExpr(AffineExpr expr, unsigned numDims,
                                           ValueRange operands) {
  if (auto dim = dyn_cast<AffineDimExpr>(expr))
    return getName(operands[dim.getPosition()]).str();
  if (auto symbol = dyn_cast<AffineSymbolExpr>(expr))
    return getName(operands[numDims + symbol.getPosition()]).str();
  if (auto constant = dyn_cast<AffineConstantExpr>(expr))
    return llvm::itostr(constant.getValue());

  auto binary = cast<AffineBinaryOpExpr>(expr);
  AffineExpr lhs = binary.getLHS(), rhs = binary.getRHS();
  auto get = [&](AffineExpr operand) {
    return getAffineExpr(operand, numDims, operands);
  };
  // Parenthesize an operand of an infix operator if it is an infix expression
  // of the given kinds.
  auto getOperand = [&](AffineExpr operand,
                        ArrayRef<AffineExprKind> parenthesized) {
    std::string str = get(operand);
    if (llvm::is_contained(parenthesized, operand.getKind()))
      return "(" + str + ")";
    return str;
  };
  auto getCall = [&](StringRef helper) {
    usedHelpers.insert(helper);
    return (helper + "(" + get(lhs) + ", " + get(rhs) + ")").str();
  };

  switch (expr.getKind()) {
  case AffineExprKind::Add: {
    // Print `a + -c` as `a - c`, and `a + b * -c` as `a - b * c`.
    if (auto constant = dyn_cast<AffineConstantExpr>(rhs);
        constant && constant.getValue() < 0)
      return get(lhs) + " - " + llvm::itostr(-constant.getValue());
    if (auto mul = dyn_cast<AffineBinaryOpExpr>(rhs);
        mul && mul.getKind() == AffineExprKind::Mul) {
      if (auto constant = dyn_cast<AffineConstantExpr>(mul.getRHS());
          constant && constant.getValue() < 0) {
        std::string result =
            get(lhs) + " - " + getOperand(mul.getLHS(), {AffineExprKind::Add});
        if (constant.getValue() != -1)
          result += " * " + llvm::itostr(-constant.getValue());
        return result;
      }
    }
    return get(lhs) + " + " + getOperand(rhs, {AffineExprKind::Add});
  }
  case AffineExprKind::Mul:
    // Print `a * -1` as `-a`.
    if (auto constant = dyn_cast<AffineConstantExpr>(rhs);
        constant && constant.getValue() == -1)
      return "-" + getOperand(lhs, {AffineExprKind::Add});
    return getOperand(lhs, {AffineExprKind::Add}) + " * " +
           getOperand(rhs, {AffineExprKind::Add, AffineExprKind::Mul});
  case AffineExprKind::FloorDiv:
    return getCall("affine_floordiv");
  case AffineExprKind::CeilDiv:
    return getCall("affine_ceildiv");
  case AffineExprKind::Mod:
    return getCall("affine_mod");
  default:
    llvm_unreachable("unknown affine expression");
  }
}

SmallVector<std::string>
VitisHLSEmitter::getAffineMapExprs(AffineMap map, ValueRange operands) {
  SmallVector<std::string> exprs;
  for (AffineExpr expr : map.getResults())
    exprs.push_back(getAffineExpr(expr, map.getNumDims(), operands));
  return exprs;
}

/// Return the minimum or maximum of the results of an affine map.
std::string VitisHLSEmitter::getAffineMinMax(AffineMap map, ValueRange operands,
                                             bool isMax) {
  SmallVector<std::string> exprs = getAffineMapExprs(map, operands);
  StringRef helper = isMax ? "affine_max" : "affine_min";
  std::string result = exprs.pop_back_val();
  while (!exprs.empty()) {
    usedHelpers.insert(helper);
    result = (helper + "(" + exprs.pop_back_val() + ", " + result + ")").str();
  }
  return result;
}

//===----------------------------------------------------------------------===//
// Pragmas
//===----------------------------------------------------------------------===//

/// Return the options of a pragma attribute as a string of space-prefixed
/// `key=value` pairs, skipping the keys in `exclude`. The keys in `leading` are
/// emitted first, in the given order, followed by the remaining keys.
FailureOr<std::string>
VitisHLSEmitter::getPragmaOptions(Location loc, StringRef attrName,
                                  Attribute attr, ArrayRef<StringRef> exclude,
                                  ArrayRef<StringRef> leading) {
  if (isa<UnitAttr>(attr))
    return std::string();
  auto dict = dyn_cast<DictionaryAttr>(attr);
  if (!dict)
    return emitError(loc) << "'" << attrName
                          << "' must be a unit or dictionary attribute";

  SmallVector<NamedAttribute> sorted(dict.getValue());
  llvm::stable_sort(sorted, [&](NamedAttribute lhs, NamedAttribute rhs) {
    return llvm::find(leading, lhs.getName().getValue()) <
           llvm::find(leading, rhs.getName().getValue());
  });

  std::string options;
  for (NamedAttribute option : sorted) {
    StringRef key = option.getName().getValue();
    if (llvm::is_contained(exclude, key))
      continue;
    if (!isPragmaToken(key))
      return emitError(loc)
             << "invalid option '" << key << "' in '" << attrName << "'";
    options += " ";
    options += key;

    Attribute value = option.getValue();
    if (isa<UnitAttr>(value))
      continue;
    if (auto intAttr = dyn_cast<IntegerAttr>(value);
        intAttr && !isa<BoolAttr>(intAttr)) {
      options += "=" + llvm::itostr(intAttr.getInt());
      continue;
    }
    if (auto strAttr = dyn_cast<StringAttr>(value);
        strAttr && isPragmaToken(strAttr.getValue())) {
      options += ("=" + strAttr.getValue()).str();
      continue;
    }
    return emitError(loc) << "option '" << key << "' in '" << attrName
                          << "' must be a unit, integer, or identifier string "
                             "attribute";
  }
  return options;
}

/// Emit `#pragma HLS <pragma>` with the options in `attr`, if present.
LogicalResult VitisHLSEmitter::emitPragma(Location loc, StringRef pragma,
                                          Attribute attr, StringRef attrName) {
  if (!attr)
    return success();
  auto options = getPragmaOptions(loc, attrName, attr);
  if (failed(options))
    return failure();
  os << "#pragma HLS " << pragma << *options << "\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitInterfacePragma(Location loc, Attribute attr,
                                                   StringRef port) {
  if (!attr)
    return success();
  auto dict = dyn_cast<DictionaryAttr>(attr);
  auto mode = dict ? dict.getAs<StringAttr>("mode") : StringAttr();
  if (!mode || !isPragmaToken(mode.getValue()))
    return emitError(loc) << "'" << interfaceAttrName
                          << "' must be a dictionary with a 'mode' string";
  auto options = getPragmaOptions(loc, interfaceAttrName, attr, {"mode"});
  if (failed(options))
    return failure();
  os << "#pragma HLS interface mode=" << mode.getValue() << " port=" << port
     << *options << "\n";
  return success();
}

/// Emit one `array_partition` pragma per partition described by `attr`.
LogicalResult VitisHLSEmitter::emitArrayPartitionPragmas(Location loc,
                                                         Attribute attr,
                                                         StringRef variable,
                                                         Type type) {
  if (!attr)
    return success();
  if (!isa<MemRefType>(type))
    return emitError(loc) << "'" << arrayPartitionAttrName
                          << "' requires a memref, but got " << type;

  SmallVector<Attribute> partitions;
  if (auto array = dyn_cast<ArrayAttr>(attr))
    llvm::append_range(partitions, array);
  else
    partitions.push_back(attr);

  for (Attribute partition : partitions) {
    auto options = getPragmaOptions(loc, arrayPartitionAttrName, partition,
                                    /*exclude=*/{},
                                    /*leading=*/{"type", "factor", "dim"});
    if (failed(options))
      return failure();
    os << "#pragma HLS array_partition variable=" << variable << *options
       << "\n";
  }
  return success();
}

/// Emit the pragmas of a loop at the start of its body.
LogicalResult VitisHLSEmitter::emitLoopPragmas(Operation *op) {
  if (failed(emitPragma(op->getLoc(), "pipeline", op->getAttr(pipelineAttrName),
                        pipelineAttrName)))
    return failure();
  return emitPragma(op->getLoc(), "unroll", op->getAttr(unrollAttrName),
                    unrollAttrName);
}

//===----------------------------------------------------------------------===//
// Statements
//===----------------------------------------------------------------------===//

/// Emit `T v = expr;` for the single scalar result of `op`.
LogicalResult VitisHLSEmitter::emitAssign(Operation *op, const Twine &expr) {
  Value result = op->getResult(0);
  auto typeName = getScalarType(op->getLoc(), result.getType());
  if (failed(typeName))
    return failure();
  os << *typeName << " " << addName(result) << " = " << expr << ";\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitBinary(Operation *op, StringRef opStr,
                                          const Twine &lhs, const Twine &rhs) {
  return emitAssign(op, lhs + " " + opStr + " " + rhs);
}

/// Emit assignments of `sources` to the variables `targets`. `loopCarried` are
/// the values that refer to `targets` within the current region. If a source
/// refers to a target that is overwritten before it is read, all sources are
/// first copied to temporaries.
LogicalResult VitisHLSEmitter::emitAssignments(Location loc,
                                               ArrayRef<StringRef> targets,
                                               ValueRange sources,
                                               ValueRange loopCarried) {
  bool needsTemporaries = false;
  for (auto [i, source] : llvm::enumerate(sources))
    for (auto [j, carried] : llvm::enumerate(loopCarried))
      if (source == carried && j < i)
        needsTemporaries = true;

  SmallVector<StringRef> sourceNames;
  for (Value source : sources) {
    if (!needsTemporaries) {
      sourceNames.push_back(getName(source));
      continue;
    }
    auto typeName = getScalarType(loc, source.getType());
    if (failed(typeName))
      return failure();
    StringRef temporary = newLocalName();
    os << *typeName << " " << temporary << " = " << getName(source) << ";\n";
    sourceNames.push_back(temporary);
  }

  for (auto [target, source] : llvm::zip(targets, sourceNames))
    if (target != source)
      os << target << " = " << source << ";\n";
  return success();
}

/// Declare the variables holding loop-carried values before a loop. They are
/// shared by the region iter args and the loop results.
LogicalResult
VitisHLSEmitter::emitLoopCarried(Location loc, ValueRange results,
                                 ValueRange inits, ValueRange iterArgs,
                                 SmallVectorImpl<StringRef> &vars) {
  for (auto [result, init, iterArg] : llvm::zip(results, inits, iterArgs)) {
    auto typeName = getScalarType(loc, result.getType());
    if (failed(typeName))
      return failure();
    StringRef name = addName(result);
    valueNames[iterArg] = name;
    vars.push_back(name);
    os << *typeName << " " << name << " = " << getName(init) << ";\n";
  }
  return success();
}

/// Emit the body of a `for` loop, after its header, and the closing brace.
LogicalResult VitisHLSEmitter::emitLoopBody(Operation *op, Block &body,
                                            ArrayRef<StringRef> vars,
                                            ValueRange iterArgs) {
  os.indent();
  if (failed(emitLoopPragmas(op)) || failed(emitBlock(body)) ||
      failed(emitAssignments(op->getLoc(), vars,
                             body.getTerminator()->getOperands(), iterArgs)))
    return failure();
  os.unindent();
  os << "}\n";
  return success();
}

/// Emit an `if` statement. Results are declared before the `if` and assigned
/// in each branch from the operands of the branch terminators.
LogicalResult VitisHLSEmitter::emitIf(Operation *op, StringRef cond,
                                      Block *thenBlock, Block *elseBlock) {
  SmallVector<StringRef> vars;
  for (Value result : op->getResults()) {
    auto typeName = getScalarType(op->getLoc(), result.getType());
    if (failed(typeName))
      return failure();
    StringRef name = addName(result);
    vars.push_back(name);
    os << *typeName << " " << name << ";\n";
  }

  os << "if (" << cond << ") {\n";
  os.indent();
  if (failed(emitBlock(*thenBlock)) ||
      failed(emitAssignments(op->getLoc(), vars,
                             thenBlock->getTerminator()->getOperands(), {})))
    return failure();
  os.unindent();

  // Omit the else branch if it is empty.
  if (elseBlock &&
      (!llvm::hasSingleElement(*elseBlock) || op->getNumResults() > 0)) {
    os << "} else {\n";
    os.indent();
    if (failed(emitBlock(*elseBlock)) ||
        failed(emitAssignments(op->getLoc(), vars,
                               elseBlock->getTerminator()->getOperands(), {})))
      return failure();
    os.unindent();
  }
  os << "}\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitBlock(Block &block) {
  for (Operation &op : block) {
    // Region terminators are emitted by their parent operation.
    if (isa<scf::YieldOp, scf::ConditionOp, affine::AffineYieldOp>(op))
      continue;
    if (failed(emitOp(&op)))
      return failure();
  }
  return success();
}

//===----------------------------------------------------------------------===//
// Functions
//===----------------------------------------------------------------------===//

/// Emit the signature of a function, without a trailing semicolon or body.
/// This resets the local names and assigns names to the function arguments.
/// Functions with multiple results return them through trailing reference
/// parameters.
LogicalResult VitisHLSEmitter::emitSignature(func::FuncOp op) {
  resetLocalNames();
  FunctionType type = op.getFunctionType();
  if (type.getNumResults() == 1) {
    auto resultType = getScalarType(op.getLoc(), type.getResult(0));
    if (failed(resultType))
      return failure();
    os << *resultType;
  } else {
    os << "void";
  }

  os << " " << symbolNames.lookup(op.getSymNameAttr()) << "(";
  llvm::ListSeparator separator;
  for (auto [i, argType] : llvm::enumerate(type.getInputs())) {
    os << separator;
    StringRef name = localNames.newName("arg" + Twine(i));
    if (!op.isExternal())
      valueNames[op.getArgument(i)] = name;
    if (failed(emitDecl(op.getLoc(), argType, name, /*isArgument=*/true)))
      return failure();
  }
  if (type.getNumResults() > 1) {
    for (auto [i, resultType] : llvm::enumerate(type.getResults())) {
      os << separator;
      auto typeName = getScalarType(op.getLoc(), resultType);
      if (failed(typeName))
        return failure();
      StringRef name = localNames.newName("res" + Twine(i));
      resultNames.push_back(name);
      os << *typeName << " &" << name;
    }
  }
  os << ")";
  return success();
}

LogicalResult VitisHLSEmitter::emitFunc(func::FuncOp op) {
  if (!op.isExternal() && !llvm::hasSingleElement(op.getBody()))
    return op.emitOpError("with multiple blocks cannot be emitted to Vitis HLS "
                          "C++; use structured control flow (scf) instead");

  // Pragmas are emitted into the function body, so external functions cannot
  // have any. Results only have ports of their own if there are several.
  SmallVector<StringRef> funcPragmas, argPragmas, resultPragmas;
  if (!op.isExternal()) {
    funcPragmas = {pipelineAttrName, interfaceAttrName};
    argPragmas = {interfaceAttrName, arrayPartitionAttrName};
    if (op.getNumResults() > 1)
      resultPragmas = {interfaceAttrName};
  }
  if (failed(verifyPragmaAttrs(op.getLoc(), op->getDiscardableAttrs(),
                               funcPragmas, "'" + op.getSymName() + "'")))
    return failure();
  auto funcInterface = cast<FunctionOpInterface>(op.getOperation());
  for (unsigned i = 0, e = op.getNumArguments(); i < e; ++i) {
    Location argLoc =
        op.isExternal() ? op.getLoc() : op.getArgument(i).getLoc();
    if (failed(verifyPragmaAttrs(
            argLoc, funcInterface.getArgAttrs(i), argPragmas,
            "argument " + Twine(i) + " of '" + op.getSymName() + "'")))
      return failure();
  }
  for (unsigned i = 0, e = op.getNumResults(); i < e; ++i)
    if (failed(verifyPragmaAttrs(
            op.getLoc(), funcInterface.getResultAttrs(i), resultPragmas,
            "result " + Twine(i) + " of '" + op.getSymName() + "'")))
      return failure();

  if (failed(emitSignature(op)))
    return failure();
  if (op.isExternal()) {
    os << ";\n\n";
    return success();
  }

  os << " {\n";
  os.indent();
  for (BlockArgument arg : op.getArguments())
    if (failed(emitInterfacePragma(
            arg.getLoc(), op.getArgAttr(arg.getArgNumber(), interfaceAttrName),
            getName(arg))))
      return failure();
  for (auto [i, name] : llvm::enumerate(resultNames))
    if (failed(emitInterfacePragma(
            op.getLoc(), op.getResultAttr(i, interfaceAttrName), name)))
      return failure();
  if (failed(emitInterfacePragma(op.getLoc(), op->getAttr(interfaceAttrName),
                                 "return")))
    return failure();
  for (BlockArgument arg : op.getArguments())
    if (failed(emitArrayPartitionPragmas(
            arg.getLoc(),
            op.getArgAttr(arg.getArgNumber(), arrayPartitionAttrName),
            getName(arg), arg.getType())))
      return failure();
  if (failed(emitPragma(op.getLoc(), "pipeline", op->getAttr(pipelineAttrName),
                        pipelineAttrName)))
    return failure();

  if (failed(emitBlock(op.front())))
    return failure();
  os.unindent();
  os << "}\n\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitOp(func::CallOp op) {
  std::string call =
      symbolNames.lookup(op.getCalleeAttr().getAttr()).str() + "(";
  llvm::ListSeparator separator;
  for (Value operand : op.getOperands()) {
    call += separator;
    // Constant globals are passed to non-const parameters.
    if (constantMemrefs.contains(operand)) {
      auto pointerType =
          getArrayPointerType(op.getLoc(), cast<MemRefType>(operand.getType()));
      if (failed(pointerType))
        return failure();
      call +=
          "const_cast<" + *pointerType + ">(" + getName(operand).str() + ")";
      continue;
    }
    call += getName(operand);
  }

  // Multiple results are returned through variables passed by reference.
  if (op.getNumResults() > 1) {
    for (Value result : op.getResults()) {
      auto typeName = getScalarType(op.getLoc(), result.getType());
      if (failed(typeName))
        return failure();
      StringRef name = addName(result);
      os << *typeName << " " << name << ";\n";
      call += separator;
      call += name;
    }
  }
  call += ")";

  if (op.getNumResults() == 1)
    return emitAssign(op, call);
  os << call << ";\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitOp(func::ReturnOp op) {
  // The return is the last operation of the function, so it only needs to be
  // emitted if it returns a value.
  if (!resultNames.empty())
    return emitAssignments(op.getLoc(), resultNames, op.getOperands(), {});
  if (op.getNumOperands() == 1)
    os << "return " << getName(op.getOperand(0)) << ";\n";
  return success();
}

//===----------------------------------------------------------------------===//
// Structured Control Flow
//===----------------------------------------------------------------------===//

LogicalResult VitisHLSEmitter::emitOp(scf::ForOp op) {
  SmallVector<StringRef> vars;
  if (failed(emitLoopCarried(op.getLoc(), op.getResults(), op.getInitArgs(),
                             op.getRegionIterArgs(), vars)))
    return failure();

  Value iv = op.getInductionVar();
  auto ivType = getScalarType(op.getLoc(), iv.getType());
  if (failed(ivType))
    return failure();
  StringRef ivName = addName(iv);
  std::string cond;
  if (op.getUnsignedCmp())
    cond = getUnsigned(iv) + " < " + getUnsigned(op.getUpperBound());
  else
    cond = getSigned(iv) + " < " + getSigned(op.getUpperBound());

  os << "for (" << *ivType << " " << ivName << " = "
     << getName(op.getLowerBound()) << "; " << cond << "; " << ivName
     << " += " << getName(op.getStep()) << ") {\n";
  return emitLoopBody(op, *op.getBody(), vars, op.getRegionIterArgs());
}

LogicalResult VitisHLSEmitter::emitOp(scf::IfOp op) {
  return emitIf(op, getName(op.getCondition()), op.thenBlock(), op.elseBlock());
}

/// Emit a while loop as `while (true)`, which evaluates the before region,
/// exits if the condition is false, and evaluates the after region. Values
/// forwarded by the condition live in variables shared by the after region
/// arguments and the loop results.
LogicalResult VitisHLSEmitter::emitOp(scf::WhileOp op) {
  SmallVector<StringRef> beforeVars, afterVars;
  for (auto [init, arg] : llvm::zip(op.getInits(), op.getBeforeArguments())) {
    auto typeName = getScalarType(op.getLoc(), arg.getType());
    if (failed(typeName))
      return failure();
    StringRef name = addName(arg);
    beforeVars.push_back(name);
    os << *typeName << " " << name << " = " << getName(init) << ";\n";
  }
  for (auto [result, arg] :
       llvm::zip(op.getResults(), op.getAfterArguments())) {
    auto typeName = getScalarType(op.getLoc(), result.getType());
    if (failed(typeName))
      return failure();
    StringRef name = addName(result);
    valueNames[arg] = name;
    afterVars.push_back(name);
    os << *typeName << " " << name << ";\n";
  }

  // Values of one region are not visible in the other, so the assignments
  // between the regions cannot overwrite a variable that is still read.
  scf::ConditionOp condition = op.getConditionOp();
  os << "while (true) {\n";
  os.indent();
  if (failed(emitLoopPragmas(op)) || failed(emitBlock(*op.getBeforeBody())) ||
      failed(emitAssignments(op.getLoc(), afterVars, condition.getArgs(), {})))
    return failure();
  os << "if (!" << getName(condition.getCondition()) << ")\n";
  os.indent();
  os << "break;\n";
  os.unindent();
  if (failed(emitBlock(*op.getAfterBody())) ||
      failed(emitAssignments(op.getLoc(), beforeVars,
                             op.getYieldOp().getOperands(), {})))
    return failure();
  os.unindent();
  os << "}\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitOp(affine::AffineForOp op) {
  SmallVector<StringRef> vars;
  if (failed(emitLoopCarried(op.getLoc(), op.getResults(), op.getInits(),
                             op.getRegionIterArgs(), vars)))
    return failure();

  // Multiple lower bounds are combined by their maximum, and multiple upper
  // bounds by their minimum.
  std::string lowerBound = getAffineMinMax(
      op.getLowerBoundMap(), op.getLowerBoundOperands(), /*isMax=*/true);
  std::string upperBound = getAffineMinMax(
      op.getUpperBoundMap(), op.getUpperBoundOperands(), /*isMax=*/false);
  StringRef ivName = addName(op.getInductionVar());
  os << "for (int " << ivName << " = " << lowerBound << "; " << ivName << " < "
     << upperBound << "; " << ivName << " += " << op.getStepAsInt() << ") {\n";
  return emitLoopBody(op, *op.getBody(), vars, op.getRegionIterArgs());
}

LogicalResult VitisHLSEmitter::emitOp(affine::AffineIfOp op) {
  IntegerSet set = op.getIntegerSet();
  std::string cond;
  for (unsigned i = 0, e = set.getNumConstraints(); i < e; ++i) {
    if (i > 0)
      cond += " && ";
    cond +=
        getAffineExpr(set.getConstraint(i), set.getNumDims(), op.getOperands());
    cond += set.isEq(i) ? " == 0" : " >= 0";
  }
  if (cond.empty())
    cond = "true";
  return emitIf(op, cond, op.getThenBlock(),
                op.hasElse() ? op.getElseBlock() : nullptr);
}

//===----------------------------------------------------------------------===//
// Arithmetic
//===----------------------------------------------------------------------===//

LogicalResult VitisHLSEmitter::emitOp(arith::ConstantOp op) {
  auto literal = getLiteral(op.getLoc(), op.getValue(), op.getType());
  if (failed(literal))
    return failure();
  return emitAssign(op, *literal);
}

LogicalResult VitisHLSEmitter::emitOp(arith::CmpIOp op) {
  Value lhs = op.getLhs(), rhs = op.getRhs();
  switch (op.getPredicate()) {
  case arith::CmpIPredicate::eq:
    return emitBinary(op, "==", getName(lhs), getName(rhs));
  case arith::CmpIPredicate::ne:
    return emitBinary(op, "!=", getName(lhs), getName(rhs));
  case arith::CmpIPredicate::slt:
    return emitBinary(op, "<", getSigned(lhs), getSigned(rhs));
  case arith::CmpIPredicate::sle:
    return emitBinary(op, "<=", getSigned(lhs), getSigned(rhs));
  case arith::CmpIPredicate::sgt:
    return emitBinary(op, ">", getSigned(lhs), getSigned(rhs));
  case arith::CmpIPredicate::sge:
    return emitBinary(op, ">=", getSigned(lhs), getSigned(rhs));
  case arith::CmpIPredicate::ult:
    return emitBinary(op, "<", getUnsigned(lhs), getUnsigned(rhs));
  case arith::CmpIPredicate::ule:
    return emitBinary(op, "<=", getUnsigned(lhs), getUnsigned(rhs));
  case arith::CmpIPredicate::ugt:
    return emitBinary(op, ">", getUnsigned(lhs), getUnsigned(rhs));
  case arith::CmpIPredicate::uge:
    return emitBinary(op, ">=", getUnsigned(lhs), getUnsigned(rhs));
  }
  llvm_unreachable("unknown cmpi predicate");
}

LogicalResult VitisHLSEmitter::emitOp(arith::CmpFOp op) {
  // C++ comparisons other than `!=` are false if either operand is NaN, which
  // matches the ordered predicates. Unordered predicates negate the inverse
  // ordered comparison.
  StringRef a = getName(op.getLhs()), b = getName(op.getRhs());
  switch (op.getPredicate()) {
  case arith::CmpFPredicate::AlwaysFalse:
    return emitAssign(op, "false");
  case arith::CmpFPredicate::AlwaysTrue:
    return emitAssign(op, "true");
  case arith::CmpFPredicate::OEQ:
    return emitBinary(op, "==", a, b);
  case arith::CmpFPredicate::OGT:
    return emitBinary(op, ">", a, b);
  case arith::CmpFPredicate::OGE:
    return emitBinary(op, ">=", a, b);
  case arith::CmpFPredicate::OLT:
    return emitBinary(op, "<", a, b);
  case arith::CmpFPredicate::OLE:
    return emitBinary(op, "<=", a, b);
  case arith::CmpFPredicate::ONE:
    return emitAssign(op, a + " < " + b + " || " + a + " > " + b);
  case arith::CmpFPredicate::ORD:
    return emitAssign(op, a + " == " + a + " && " + b + " == " + b);
  case arith::CmpFPredicate::UEQ:
    return emitAssign(op, "!(" + a + " < " + b + " || " + a + " > " + b + ")");
  case arith::CmpFPredicate::UGT:
    return emitAssign(op, "!(" + a + " <= " + b + ")");
  case arith::CmpFPredicate::UGE:
    return emitAssign(op, "!(" + a + " < " + b + ")");
  case arith::CmpFPredicate::ULT:
    return emitAssign(op, "!(" + a + " >= " + b + ")");
  case arith::CmpFPredicate::ULE:
    return emitAssign(op, "!(" + a + " > " + b + ")");
  case arith::CmpFPredicate::UNE:
    return emitBinary(op, "!=", a, b);
  case arith::CmpFPredicate::UNO:
    return emitAssign(op, a + " != " + a + " || " + b + " != " + b);
  }
  llvm_unreachable("unknown cmpf predicate");
}

//===----------------------------------------------------------------------===//
// Operation Dispatch
//===----------------------------------------------------------------------===//

LogicalResult VitisHLSEmitter::emitOp(Operation *op) {
  SmallVector<StringRef> allowedPragmas;
  if (isa<scf::ForOp, scf::WhileOp, affine::AffineForOp>(op))
    allowedPragmas = {pipelineAttrName, unrollAttrName};
  else if (isa<memref::AllocOp, memref::AllocaOp>(op))
    allowedPragmas = {arrayPartitionAttrName};
  if (failed(verifyPragmaAttrs(op->getLoc(), op->getDiscardableAttrs(),
                               allowedPragmas,
                               "'" + op->getName().getStringRef() + "'")))
    return failure();

  // Return the C++ type of the first result, for casts.
  auto resultType = [&]() {
    return getScalarType(op->getLoc(), op->getResultTypes()[0]);
  };
  auto isI1 = [](Value value) { return value.getType().isInteger(1); };
  // Writing to a constant global is undefined, and would not compile.
  auto checkWritable = [&](Value memref) -> LogicalResult {
    if (constantMemrefs.contains(memref))
      return op->emitOpError("writes to a constant global");
    return success();
  };

  return TypeSwitch<Operation *, LogicalResult>(op)
      .Case<func::CallOp, func::ReturnOp, scf::ForOp, scf::IfOp, scf::WhileOp,
            affine::AffineForOp, affine::AffineIfOp, arith::ConstantOp,
            arith::CmpIOp, arith::CmpFOp>([&](auto op) { return emitOp(op); })

      // Integer arithmetic. Addition and subtraction of i1 is XOR, and
      // multiplication is AND.
      .Case<arith::AddIOp>([&](auto op) {
        return emitBinary(op, isI1(op.getLhs()) ? "^" : "+",
                          getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::SubIOp>([&](auto op) {
        return emitBinary(op, isI1(op.getLhs()) ? "^" : "-",
                          getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::MulIOp>([&](auto op) {
        return emitBinary(op, isI1(op.getLhs()) ? "&" : "*",
                          getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::AndIOp>([&](auto op) {
        return emitBinary(op, "&", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::OrIOp>([&](auto op) {
        return emitBinary(op, "|", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::XOrIOp>([&](auto op) {
        return emitBinary(op, "^", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::DivSIOp>([&](auto op) {
        return emitBinary(op, "/", getSigned(op.getLhs()),
                          getSigned(op.getRhs()));
      })
      .Case<arith::DivUIOp>([&](auto op) {
        return emitBinary(op, "/", getUnsigned(op.getLhs()),
                          getUnsigned(op.getRhs()));
      })
      .Case<arith::RemSIOp>([&](auto op) {
        return emitBinary(op, "%", getSigned(op.getLhs()),
                          getSigned(op.getRhs()));
      })
      .Case<arith::RemUIOp>([&](auto op) {
        return emitBinary(op, "%", getUnsigned(op.getLhs()),
                          getUnsigned(op.getRhs()));
      })
      .Case<arith::ShLIOp>([&](auto op) {
        return emitBinary(op, "<<", getName(op.getLhs()),
                          getUnsigned(op.getRhs()));
      })
      .Case<arith::ShRUIOp>([&](auto op) {
        return emitBinary(op, ">>", getUnsigned(op.getLhs()),
                          getUnsigned(op.getRhs()));
      })
      .Case<arith::ShRSIOp>([&](auto op) {
        return emitBinary(op, ">>", getSigned(op.getLhs()),
                          getUnsigned(op.getRhs()));
      })
      .Case<arith::MaxSIOp, arith::MinSIOp, arith::MaxUIOp, arith::MinUIOp>(
          [&](auto op) {
            bool isSigned =
                isa<arith::MaxSIOp, arith::MinSIOp>(op.getOperation());
            bool isMax = isa<arith::MaxSIOp, arith::MaxUIOp>(op.getOperation());
            Value lhs = op.getLhs(), rhs = op.getRhs();
            std::string a = isSigned ? getSigned(lhs) : getUnsigned(lhs);
            std::string b = isSigned ? getSigned(rhs) : getUnsigned(rhs);
            return emitAssign(op, Twine(a) + (isMax ? " > " : " < ") + b +
                                      " ? " + getName(lhs) + " : " +
                                      getName(rhs));
          })
      .Case<arith::SelectOp>([&](auto op) {
        return emitAssign(op, getName(op.getCondition()) + " ? " +
                                  getName(op.getTrueValue()) + " : " +
                                  getName(op.getFalseValue()));
      })

      // Integer casts.
      .Case<arith::ExtSIOp, arith::IndexCastOp>([&](auto op) {
        auto expr = getIntCast(op.getLoc(), op.getIn(), op.getType(),
                               /*isSigned=*/true);
        return failed(expr) ? failure() : emitAssign(op, *expr);
      })
      .Case<arith::ExtUIOp, arith::TruncIOp, arith::IndexCastUIOp>(
          [&](auto op) {
            auto expr = getIntCast(op.getLoc(), op.getIn(), op.getType(),
                                   /*isSigned=*/false);
            return failed(expr) ? failure() : emitAssign(op, *expr);
          })

      // Floating-point arithmetic.
      .Case<arith::AddFOp>([&](auto op) {
        return emitBinary(op, "+", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::SubFOp>([&](auto op) {
        return emitBinary(op, "-", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::MulFOp>([&](auto op) {
        return emitBinary(op, "*", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::DivFOp>([&](auto op) {
        return emitBinary(op, "/", getName(op.getLhs()), getName(op.getRhs()));
      })
      .Case<arith::NegFOp>([&](auto op) {
        return emitAssign(op, "-" + getName(op.getOperand()));
      })

      // Floating-point casts. Conversions between integers and `half` go
      // through `float`, which represents every finite `half` exactly.
      .Case<arith::SIToFPOp, arith::UIToFPOp>([&](auto op) -> LogicalResult {
        // Only integers of up to 64 bits are implicitly convertible.
        if (getIntWidth(op.getIn().getType()) > 64)
          return op.emitOpError("with operands wider than 64 bits cannot be "
                                "emitted to Vitis HLS C++");
        auto typeName = resultType();
        if (failed(typeName))
          return failure();
        std::string in = isa<arith::SIToFPOp>(op.getOperation())
                             ? getSigned(op.getIn())
                             : getUnsigned(op.getIn());
        if (op.getType().isF16())
          in = "static_cast<float>(" + in + ")";
        return emitAssign(op, "static_cast<" + *typeName + ">(" + in + ")");
      })
      .Case<arith::FPToSIOp, arith::FPToUIOp>([&](auto op) {
        StringRef apType =
            isa<arith::FPToSIOp>(op.getOperation()) ? "ap_int" : "ap_uint";
        std::string in = getName(op.getIn()).str();
        if (op.getIn().getType().isF16())
          in = "static_cast<float>(" + in + ")";
        return emitAssign(op, apType + "<" + Twine(getIntWidth(op.getType())) +
                                  ">(" + in + ")");
      })
      .Case<arith::ExtFOp, arith::TruncFOp>([&](auto op) -> LogicalResult {
        auto typeName = resultType();
        if (failed(typeName))
          return failure();
        return emitAssign(op, "static_cast<" + Twine(*typeName) + ">(" +
                                  getName(op.getIn()) + ")");
      })

      // Memories. Allocations are emitted as local arrays.
      .Case<memref::AllocaOp, memref::AllocOp>([&](auto op) -> LogicalResult {
        StringRef name = addName(op.getResult());
        if (failed(emitDecl(op.getLoc(), op.getType(), name)))
          return failure();
        os << ";\n";
        return emitArrayPartitionPragmas(op.getLoc(),
                                         op->getAttr(arrayPartitionAttrName),
                                         name, op.getType());
      })
      .Case<memref::DeallocOp>([&](auto) { return success(); })
      .Case<memref::GetGlobalOp>([&](auto op) {
        StringAttr global = op.getNameAttr().getAttr();
        valueNames[op.getResult()] = symbolNames.lookup(global);
        if (constantGlobals.contains(global))
          constantMemrefs.insert(op.getResult());
        return success();
      })
      .Case<memref::CastOp>([&](auto op) -> LogicalResult {
        // Casts between ranked memrefs only change static size information,
        // so the result refers to the same array.
        if (!isa<MemRefType>(op.getSource().getType()) ||
            !isa<MemRefType>(op.getType()))
          return op.emitOpError("with unranked memrefs cannot be emitted to "
                                "Vitis HLS C++");
        valueNames[op.getResult()] = getName(op.getSource());
        if (constantMemrefs.contains(op.getSource()))
          constantMemrefs.insert(op.getResult());
        return success();
      })
      .Case<memref::DimOp>([&](auto op) -> LogicalResult {
        auto type = dyn_cast<MemRefType>(op.getSource().getType());
        std::optional<int64_t> index = op.getConstantIndex();
        if (!type || !index || *index >= type.getRank() ||
            type.isDynamicDim(*index))
          return op.emitOpError("of a dynamically sized dimension cannot be "
                                "emitted to Vitis HLS C++");
        return emitAssign(op, Twine(type.getDimSize(*index)));
      })
      .Case<memref::LoadOp>([&](auto op) {
        return emitAssign(op, getAccess(op.getMemRef(), op.getIndices()));
      })
      .Case<memref::StoreOp>([&](auto op) -> LogicalResult {
        if (failed(checkWritable(op.getMemRef())))
          return failure();
        os << getAccess(op.getMemRef(), op.getIndices()) << " = "
           << getName(op.getValueToStore()) << ";\n";
        return success();
      })

      // Affine operations.
      .Case<affine::AffineApplyOp>([&](auto op) {
        AffineMap map = op.getAffineMap();
        return emitAssign(op, getAffineExpr(map.getResult(0), map.getNumDims(),
                                            op.getMapOperands()));
      })
      .Case<affine::AffineMinOp, affine::AffineMaxOp>([&](auto op) {
        bool isMax = isa<affine::AffineMaxOp>(op.getOperation());
        return emitAssign(
            op, getAffineMinMax(op.getAffineMap(), op.getMapOperands(), isMax));
      })
      .Case<affine::AffineLoadOp>([&](auto op) {
        return emitAssign(
            op,
            getAccess(op.getMemRef(), getAffineMapExprs(op.getAffineMap(),
                                                        op.getMapOperands())));
      })
      .Case<affine::AffineStoreOp>([&](auto op) -> LogicalResult {
        if (failed(checkWritable(op.getMemRef())))
          return failure();
        os << getAccess(op.getMemRef(), getAffineMapExprs(op.getAffineMap(),
                                                          op.getMapOperands()))
           << " = " << getName(op.getValueToStore()) << ";\n";
        return success();
      })

      .Default([](Operation *op) {
        return op->emitOpError("cannot be emitted to Vitis HLS C++");
      });
}

//===----------------------------------------------------------------------===//
// Module
//===----------------------------------------------------------------------===//

/// Emit a global as a global array, which is `const` if the global is constant.
LogicalResult VitisHLSEmitter::emitGlobal(memref::GlobalOp op) {
  if (failed(verifyPragmaAttrs(op.getLoc(), op->getDiscardableAttrs(), {},
                               "'" + op.getSymName() + "'")))
    return failure();
  if (op.isExternal())
    return op.emitOpError("without an initial value cannot be emitted to "
                          "Vitis HLS C++");

  if (op.isPrivate())
    os << "static ";
  if (op.getConstant())
    os << "const ";
  MemRefType type = op.getType();
  if (failed(
          emitDecl(op.getLoc(), type, symbolNames.lookup(op.getSymNameAttr()))))
    return failure();

  if (op.isUninitialized()) {
    // Constant arrays must be initialized. Globals are zero-initialized.
    if (op.getConstant())
      os << " = {}";
    os << ";\n";
    return success();
  }

  auto init = dyn_cast<DenseElementsAttr>(*op.getInitialValue());
  if (!init)
    return op.emitOpError("with an initial value that is not a dense elements "
                          "attribute cannot be emitted to Vitis HLS C++");
  SmallVector<std::string> elements;
  for (Attribute element : init.getValues<Attribute>()) {
    auto literal = getLiteral(op.getLoc(), element, type.getElementType());
    if (failed(literal))
      return failure();
    elements.push_back(*literal);
  }

  // Group the elements into nested braces, one level per dimension. Rank-0
  // memrefs are declared as arrays of one element.
  SmallVector<int64_t> shape(type.getShape());
  if (shape.empty())
    shape.push_back(1);
  for (int64_t dim : llvm::reverse(shape)) {
    SmallVector<std::string> grouped;
    for (size_t i = 0, e = elements.size(); i < e; i += dim)
      grouped.push_back(
          "{" + llvm::join(ArrayRef(elements).slice(i, dim), ", ") + "}");
    elements = std::move(grouped);
  }
  os << " = " << elements.front() << ";\n";
  return success();
}

LogicalResult VitisHLSEmitter::emitModule(ModuleOp module) {
  for (const char *name : reservedNames)
    globalNames.add(name);

  SmallVector<func::FuncOp> funcs;
  SmallVector<memref::GlobalOp> globals;
  for (Operation &op : *module.getBody()) {
    if (auto func = dyn_cast<func::FuncOp>(op)) {
      funcs.push_back(func);
    } else if (auto global = dyn_cast<memref::GlobalOp>(op)) {
      globals.push_back(global);
      if (global.getConstant())
        constantGlobals.insert(global.getSymNameAttr());
    } else {
      return op.emitOpError("cannot be emitted to Vitis HLS C++");
    }
    auto symbol = cast<SymbolOpInterface>(op);
    symbolNames[symbol.getNameAttr()] =
        globalNames.newName(legalizeName(symbol.getName()));
  }

  // Globals do not depend on functions, so they are emitted first.
  for (memref::GlobalOp global : globals)
    if (failed(emitGlobal(global)))
      return failure();
  if (!globals.empty())
    os << "\n";

  // C++ requires functions to be declared before they are called. Emit
  // forward declarations for functions called before their definition.
  DenseSet<StringAttr> declared, forwardDeclared;
  for (func::FuncOp func : funcs) {
    declared.insert(func.getSymNameAttr());
    func.walk([&](func::CallOp call) {
      StringAttr callee = call.getCalleeAttr().getAttr();
      if (!declared.contains(callee))
        forwardDeclared.insert(callee);
    });
  }
  for (func::FuncOp func : funcs) {
    if (!forwardDeclared.contains(func.getSymNameAttr()))
      continue;
    if (failed(emitSignature(func)))
      return failure();
    os << ";\n";
  }
  if (!forwardDeclared.empty())
    os << "\n";

  for (func::FuncOp func : funcs) {
    // External functions are fully described by their forward declaration.
    if (func.isExternal() && forwardDeclared.contains(func.getSymNameAttr()))
      continue;
    if (failed(emitFunc(func)))
      return failure();
  }
  return success();
}

void VitisHLSEmitter::emitPrologue(raw_ostream &out) {
  out << "#include <ap_int.h>\n";
  if (needsHalf)
    out << "#include <hls_half.h>\n";
  if (needsLimits)
    out << "#include <limits>\n";
  for (const auto &helper : affineHelpers)
    if (usedHelpers.contains(helper.name))
      out << "\n" << helper.definition;
}

//===----------------------------------------------------------------------===//
// Entry Points
//===----------------------------------------------------------------------===//

LogicalResult ExportVitisHLS::exportVitisHLS(ModuleOp module,
                                             llvm::raw_ostream &os) {
  VitisHLSEmitter emitter;
  if (failed(emitter.emitModule(module)))
    return failure();
  os << getCirctVersionComment();
  emitter.emitPrologue(os);
  os << "\n" << emitter.body;
  return success();
}

void ExportVitisHLS::registerExportVitisHLSTranslation() {
  static mlir::TranslateFromMLIRRegistration toVitisHLS(
      "export-vitis-hls", "Export to Vitis HLS C++",
      [](ModuleOp module, raw_ostream &os) {
        return ExportVitisHLS::exportVitisHLS(module, os);
      },
      [](mlir::DialectRegistry &registry) {
        // The cf dialect is not supported, but is loaded to diagnose
        // unstructured control flow.
        registry.insert<affine::AffineDialect, arith::ArithDialect,
                        cf::ControlFlowDialect, func::FuncDialect,
                        memref::MemRefDialect, scf::SCFDialect>();
      });
}
