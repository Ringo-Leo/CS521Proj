// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-EMPTY:
// CHECK-NEXT: static inline int affine_floordiv(int a, int b) {
// CHECK-NEXT:   return a / b - (a % b != 0 && (a < 0) != (b < 0));
// CHECK-NEXT: }
// CHECK-EMPTY:
// CHECK-NEXT: static inline int affine_ceildiv(int a, int b) {
// CHECK-NEXT:   return a / b + (a % b != 0 && (a < 0) == (b < 0));
// CHECK-NEXT: }
// CHECK-EMPTY:
// CHECK-NEXT: static inline int affine_mod(int a, int b) {
// CHECK-NEXT:   int r = a % b;
// CHECK-NEXT:   return r < 0 ? r + b : r;
// CHECK-NEXT: }
// CHECK-EMPTY:
// CHECK-NEXT: static inline int affine_min(int a, int b) {
// CHECK-NEXT:   return a < b ? a : b;
// CHECK-NEXT: }
// CHECK-EMPTY:
// CHECK-NEXT: static inline int affine_max(int a, int b) {
// CHECK-NEXT:   return a > b ? a : b;
// CHECK-NEXT: }
// CHECK-EMPTY:
// CHECK-NEXT: void sink();

#map = affine_map<(d0)[s0] -> (d0 * 2 + s0 - 1)>

// CHECK-LABEL: void stencil(float arg0[16], float arg1[16]) {
// CHECK-NEXT:   for (int v0 = 1; v0 < 15; v0 += 1) {
// CHECK-NEXT:     #pragma HLS pipeline II=1
// CHECK-NEXT:     float v1 = arg0[v0 - 1];
// CHECK-NEXT:     float v2 = arg0[v0 + 1];
// CHECK-NEXT:     float v3 = v1 + v2;
// CHECK-NEXT:     arg1[v0] = v3;
// CHECK-NEXT:   }
// CHECK-NEXT: }
func.func @stencil(%a: memref<16xf32>, %b: memref<16xf32>) {
  affine.for %i = 1 to 15 {
    %l = affine.load %a[%i - 1] : memref<16xf32>
    %r = affine.load %a[%i + 1] : memref<16xf32>
    %s = arith.addf %l, %r : f32
    affine.store %s, %b[%i] : memref<16xf32>
  } {vitis_hls.pipeline = {II = 1 : i64}}
  return
}

// CHECK-LABEL: ap_uint<32> bounds(int arg0, int arg1, ap_uint<32> arg2[8][8]) {
// CHECK-NEXT:   ap_uint<32> v0 = 0;
// CHECK-NEXT:   ap_uint<32> v1 = v0;
// CHECK-NEXT:   for (int v2 = affine_max(arg0, arg1); v2 < affine_min(8, arg0 + 2); v2 += 2) {
// CHECK-NEXT:     ap_uint<32> v3 = arg2[affine_floordiv(v2, 2)][affine_mod(v2, 8)];
// CHECK-NEXT:     ap_uint<32> v4 = v1 + v3;
// CHECK-NEXT:     v1 = v4;
// CHECK-NEXT:   }
// CHECK-NEXT:   return v1;
// CHECK-NEXT: }
func.func @bounds(%n: index, %m: index, %a: memref<8x8xi32>) -> i32 {
  %zero = arith.constant 0 : i32
  %r = affine.for %i = max affine_map<()[s0, s1] -> (s0, s1)>()[%n, %m] to min affine_map<()[s0] -> (8, s0 + 2)>()[%n] step 2 iter_args(%acc = %zero) -> (i32) {
    %v = affine.load %a[%i floordiv 2, %i mod 8] : memref<8x8xi32>
    %next = arith.addi %acc, %v : i32
    affine.yield %next : i32
  }
  return %r : i32
}

// CHECK-LABEL: int exprs(int arg0, int arg1, int arg2) {
// CHECK-NEXT:   int v0 = arg0 * 2 + arg2 - 1;
// CHECK-NEXT:   int v1 = v0 - arg1 * 3;
// CHECK-NEXT:   int v2 = affine_ceildiv(v1 + 7, 4);
// CHECK-NEXT:   int v3 = (v2 + arg1) * 3;
// CHECK-NEXT:   int v4 = affine_min(v3, affine_min(arg0, 10));
// CHECK-NEXT:   int v5 = affine_max(affine_floordiv(v4, 3), 0);
// CHECK-NEXT:   return v5;
// CHECK-NEXT: }
func.func @exprs(%i: index, %j: index, %n: index) -> index {
  %0 = affine.apply #map(%i)[%n]
  %1 = affine.apply affine_map<(d0, d1) -> (d0 - d1 * 3)>(%0, %j)
  %2 = affine.apply affine_map<(d0) -> ((d0 + 7) ceildiv 4)>(%1)
  %3 = affine.apply affine_map<(d0, d1) -> ((d0 + d1) * 3)>(%2, %j)
  %4 = affine.min affine_map<(d0, d1) -> (d0, d1, 10)>(%3, %i)
  %5 = affine.max affine_map<(d0) -> (d0 floordiv 3, 0)>(%4)
  return %5 : index
}

// CHECK-LABEL: ap_uint<32> conditions(int arg0, int arg1) {
// CHECK-NEXT:   ap_uint<32> v0;
// CHECK-NEXT:   if (arg0 - 2 >= 0 && -arg0 + arg1 - 1 >= 0 && affine_mod(arg0, 2) == 0) {
// CHECK-NEXT:     ap_uint<32> v1 = 1;
// CHECK-NEXT:     v0 = v1;
// CHECK-NEXT:   } else {
// CHECK-NEXT:     ap_uint<32> v2 = 0;
// CHECK-NEXT:     v0 = v2;
// CHECK-NEXT:   }
// CHECK-NEXT:   if (arg0 == 0) {
// CHECK-NEXT:     sink();
// CHECK-NEXT:   }
// CHECK-NEXT:   return v0;
// CHECK-NEXT: }
func.func @conditions(%i: index, %n: index) -> i32 {
  %r = affine.if affine_set<(d0)[s0] : (d0 - 2 >= 0, s0 - d0 - 1 >= 0, d0 mod 2 == 0)>(%i)[%n] -> i32 {
    %c1 = arith.constant 1 : i32
    affine.yield %c1 : i32
  } else {
    %c0 = arith.constant 0 : i32
    affine.yield %c0 : i32
  }
  affine.if affine_set<(d0) : (d0 == 0)>(%i) {
    func.call @sink() : () -> ()
  }
  return %r : i32
}

func.func private @sink()
