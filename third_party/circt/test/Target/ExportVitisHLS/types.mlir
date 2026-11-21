// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-NEXT: #include <hls_half.h>
// CHECK-NEXT: #include <limits>
// CHECK-EMPTY:
// CHECK-NEXT: void pass(ap_int<8> arg0, ap_uint<16> arg1, ap_int<8> &res0, ap_uint<16> &res1);

// CHECK-LABEL: float half_ops(half arg0, half arg1, ap_uint<32> arg2) {
// CHECK-NEXT:   half v0 = half(1.5f);
// CHECK-NEXT:   half v1 = half(std::numeric_limits<float>::infinity());
// CHECK-NEXT:   half v2 = arg0 + v0;
// CHECK-NEXT:   half v3 = v2 * arg1;
// CHECK-NEXT:   half v4 = -v3;
// CHECK-NEXT:   bool v5 = v4 < v1;
// CHECK-NEXT:   half v6 = static_cast<half>(static_cast<float>(ap_int<32>(arg2)));
// CHECK-NEXT:   ap_uint<32> v7 = ap_int<32>(static_cast<float>(v4));
// CHECK-NEXT:   float v8 = static_cast<float>(v4);
// CHECK-NEXT:   half v9 = static_cast<half>(v8);
// CHECK-NEXT:   return v8;
// CHECK-NEXT: }
func.func @half_ops(%a: f16, %b: f16, %i: i32) -> f32 {
  %c = arith.constant 1.5 : f16
  %inf = arith.constant 0x7C00 : f16
  %0 = arith.addf %a, %c : f16
  %1 = arith.mulf %0, %b : f16
  %2 = arith.negf %1 : f16
  %3 = arith.cmpf olt, %2, %inf : f16
  %4 = arith.sitofp %i : i32 to f16
  %5 = arith.fptosi %2 : f16 to i32
  %6 = arith.extf %2 : f16 to f32
  %7 = arith.truncf %6 : f32 to f16
  return %6 : f32
}

// CHECK-LABEL: ap_int<32> signed_types(ap_int<8> arg0, ap_uint<16> arg1, ap_int<32> arg2[4], int arg3) {
// CHECK-NEXT:   ap_int<32> v0 = arg2[arg3];
// CHECK-NEXT:   ap_int<8> v1;
// CHECK-NEXT:   ap_uint<16> v2;
// CHECK-NEXT:   pass(arg0, arg1, v1, v2);
// CHECK-NEXT:   return v0;
// CHECK-NEXT: }
func.func @signed_types(%a: si8, %b: ui16, %m: memref<4xsi32>, %i: index) -> si32 {
  %0 = memref.load %m[%i] : memref<4xsi32>
  %1:2 = func.call @pass(%a, %b) : (si8, ui16) -> (si8, ui16)
  return %0 : si32
}

func.func private @pass(si8, ui16) -> (si8, ui16)
