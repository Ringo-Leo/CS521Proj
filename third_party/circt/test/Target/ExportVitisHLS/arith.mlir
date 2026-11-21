// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-NEXT: #include <limits>

// CHECK-LABEL: ap_uint<32> int_arith(ap_uint<32> arg0, ap_uint<32> arg1) {
// CHECK-NEXT:   ap_uint<32> v0 = arg0 + arg1;
// CHECK-NEXT:   ap_uint<32> v1 = v0 - arg1;
// CHECK-NEXT:   ap_uint<32> v2 = v1 * arg0;
// CHECK-NEXT:   ap_uint<32> v3 = ap_int<32>(v2) / ap_int<32>(arg1);
// CHECK-NEXT:   ap_uint<32> v4 = v3 / arg1;
// CHECK-NEXT:   ap_uint<32> v5 = ap_int<32>(v4) % ap_int<32>(arg1);
// CHECK-NEXT:   ap_uint<32> v6 = v5 % arg1;
// CHECK-NEXT:   ap_uint<32> v7 = v6 & arg0;
// CHECK-NEXT:   ap_uint<32> v8 = v7 | arg0;
// CHECK-NEXT:   ap_uint<32> v9 = v8 ^ arg0;
// CHECK-NEXT:   ap_uint<32> v10 = v9 << arg1;
// CHECK-NEXT:   ap_uint<32> v11 = v10 >> arg1;
// CHECK-NEXT:   ap_uint<32> v12 = ap_int<32>(v11) >> arg1;
// CHECK-NEXT:   ap_uint<32> v13 = ap_int<32>(v12) > ap_int<32>(arg0) ? v12 : arg0;
// CHECK-NEXT:   ap_uint<32> v14 = v13 < arg0 ? v13 : arg0;
// CHECK-NEXT:   return v14;
// CHECK-NEXT: }
func.func @int_arith(%a: i32, %b: i32) -> i32 {
  %0 = arith.addi %a, %b : i32
  %1 = arith.subi %0, %b : i32
  %2 = arith.muli %1, %a : i32
  %3 = arith.divsi %2, %b : i32
  %4 = arith.divui %3, %b : i32
  %5 = arith.remsi %4, %b : i32
  %6 = arith.remui %5, %b : i32
  %7 = arith.andi %6, %a : i32
  %8 = arith.ori %7, %a : i32
  %9 = arith.xori %8, %a : i32
  %10 = arith.shli %9, %b : i32
  %11 = arith.shrui %10, %b : i32
  %12 = arith.shrsi %11, %b : i32
  %13 = arith.maxsi %12, %a : i32
  %14 = arith.minui %13, %a : i32
  return %14 : i32
}

// CHECK-LABEL: bool bool_arith(bool arg0, bool arg1) {
// CHECK-NEXT:   bool v0 = arg0 ^ arg1;
// CHECK-NEXT:   bool v1 = v0 ^ arg1;
// CHECK-NEXT:   bool v2 = v1 & arg0;
// CHECK-NEXT:   return v2;
// CHECK-NEXT: }
func.func @bool_arith(%a: i1, %b: i1) -> i1 {
  %0 = arith.addi %a, %b : i1
  %1 = arith.subi %0, %b : i1
  %2 = arith.muli %1, %a : i1
  return %2 : i1
}

// CHECK-LABEL: bool compare(ap_uint<8> arg0, ap_uint<8> arg1, int arg2, int arg3) {
// CHECK-NEXT:   bool v0 = arg0 == arg1;
// CHECK-NEXT:   bool v1 = ap_int<8>(arg0) < ap_int<8>(arg1);
// CHECK-NEXT:   bool v2 = arg0 >= arg1;
// CHECK-NEXT:   bool v3 = arg2 < arg3;
// CHECK-NEXT:   bool v4 = ap_uint<32>(arg2) < ap_uint<32>(arg3);
// CHECK-NEXT:   bool v5 = v0 ? v1 : v2;
// CHECK-NEXT:   bool v6 = v5 & v3;
// CHECK-NEXT:   bool v7 = v6 | v4;
// CHECK-NEXT:   return v7;
// CHECK-NEXT: }
func.func @compare(%a: i8, %b: i8, %c: index, %d: index) -> i1 {
  %0 = arith.cmpi eq, %a, %b : i8
  %1 = arith.cmpi slt, %a, %b : i8
  %2 = arith.cmpi uge, %a, %b : i8
  %3 = arith.cmpi slt, %c, %d : index
  %4 = arith.cmpi ult, %c, %d : index
  %5 = arith.select %0, %1, %2 : i1
  %6 = arith.andi %5, %3 : i1
  %7 = arith.ori %6, %4 : i1
  return %7 : i1
}

// CHECK-LABEL: void constants() {
// CHECK-NEXT:   bool v0 = true;
// CHECK-NEXT:   ap_uint<32> v1 = 42;
// CHECK-NEXT:   ap_uint<32> v2 = 4294967295ull;
// CHECK-NEXT:   ap_uint<64> v3 = 18446744073709551615ull;
// CHECK-NEXT:   ap_uint<128> v4 = ap_uint<128>("340282366920938463463374607431768211455", 10);
// CHECK-NEXT:   int v5 = -3;
// CHECK-NEXT:   float v6 = 1.5f;
// CHECK-NEXT:   double v7 = 0.1;
// CHECK-NEXT:   float v8 = std::numeric_limits<float>::infinity();
// CHECK-NEXT:   double v9 = -std::numeric_limits<double>::infinity();
// CHECK-NEXT:   float v10 = std::numeric_limits<float>::quiet_NaN();
// CHECK-NEXT:   float v11 = -0.0f;
// CHECK-NEXT:   float v12 = 2.0f;
// CHECK-NEXT: }
func.func @constants() {
  %0 = arith.constant true
  %1 = arith.constant 42 : i32
  %2 = arith.constant -1 : i32
  %3 = arith.constant -1 : i64
  %4 = arith.constant 340282366920938463463374607431768211455 : i128
  %5 = arith.constant -3 : index
  %6 = arith.constant 1.5 : f32
  %7 = arith.constant 0.1 : f64
  %8 = arith.constant 0x7F800000 : f32
  %9 = arith.constant 0xFFF0000000000000 : f64
  %10 = arith.constant 0x7FC00000 : f32
  %11 = arith.constant -0.0 : f32
  %12 = arith.constant 2.0 : f32
  return
}

// CHECK-LABEL: ap_uint<64> int_casts(ap_uint<8> arg0, bool arg1, int arg2) {
// CHECK-NEXT:   ap_uint<32> v0 = ap_uint<32>(ap_int<8>(arg0));
// CHECK-NEXT:   ap_uint<32> v1 = ap_uint<32>(arg0);
// CHECK-NEXT:   bool v2 = bool(v0 & 1);
// CHECK-NEXT:   ap_uint<16> v3 = ap_uint<16>(ap_int<1>(arg1));
// CHECK-NEXT:   ap_uint<64> v4 = ap_uint<64>(arg2);
// CHECK-NEXT:   ap_uint<64> v5 = ap_uint<64>(ap_uint<32>(arg2));
// CHECK-NEXT:   int v6 = int(ap_int<8>(arg0));
// CHECK-NEXT:   int v7 = int(arg0);
// CHECK-NEXT:   int v8 = int(v4);
// CHECK-NEXT:   return v5;
// CHECK-NEXT: }
func.func @int_casts(%a: i8, %b: i1, %c: index) -> i64 {
  %0 = arith.extsi %a : i8 to i32
  %1 = arith.extui %a : i8 to i32
  %2 = arith.trunci %0 : i32 to i1
  %3 = arith.extsi %b : i1 to i16
  %4 = arith.index_cast %c : index to i64
  %5 = arith.index_castui %c : index to i64
  %6 = arith.index_cast %a : i8 to index
  %7 = arith.index_castui %a : i8 to index
  %8 = arith.index_cast %4 : i64 to index
  return %5 : i64
}

// CHECK-LABEL: double float_ops(float arg0, float arg1, ap_uint<32> arg2) {
// CHECK-NEXT:   float v0 = arg0 + arg1;
// CHECK-NEXT:   float v1 = v0 - arg1;
// CHECK-NEXT:   float v2 = v1 * arg0;
// CHECK-NEXT:   float v3 = v2 / arg1;
// CHECK-NEXT:   float v4 = -v3;
// CHECK-NEXT:   bool v5 = v4 < arg0;
// CHECK-NEXT:   bool v6 = v4 != arg0;
// CHECK-NEXT:   bool v7 = !(v4 >= arg0);
// CHECK-NEXT:   bool v8 = v4 == v4 && arg0 == arg0;
// CHECK-NEXT:   float v9 = static_cast<float>(ap_int<32>(arg2));
// CHECK-NEXT:   float v10 = static_cast<float>(arg2);
// CHECK-NEXT:   ap_uint<32> v11 = ap_int<32>(v4);
// CHECK-NEXT:   ap_uint<16> v12 = ap_uint<16>(v4);
// CHECK-NEXT:   double v13 = static_cast<double>(v4);
// CHECK-NEXT:   float v14 = static_cast<float>(v13);
// CHECK-NEXT:   return v13;
// CHECK-NEXT: }
func.func @float_ops(%a: f32, %b: f32, %c: i32) -> f64 {
  %0 = arith.addf %a, %b : f32
  %1 = arith.subf %0, %b : f32
  %2 = arith.mulf %1, %a : f32
  %3 = arith.divf %2, %b : f32
  %4 = arith.negf %3 : f32
  %5 = arith.cmpf olt, %4, %a : f32
  %6 = arith.cmpf une, %4, %a : f32
  %7 = arith.cmpf ult, %4, %a : f32
  %8 = arith.cmpf ord, %4, %a : f32
  %9 = arith.sitofp %c : i32 to f32
  %10 = arith.uitofp %c : i32 to f32
  %11 = arith.fptosi %4 : f32 to i32
  %12 = arith.fptoui %4 : f32 to i16
  %13 = arith.extf %4 : f32 to f64
  %14 = arith.truncf %13 : f64 to f32
  return %13 : f64
}
