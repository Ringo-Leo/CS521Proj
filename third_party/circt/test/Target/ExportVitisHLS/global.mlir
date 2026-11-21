// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-EMPTY:
// CHECK-NEXT: static const ap_uint<8> table[2][3] = {{[{][{]}}1, 2, 3}, {255, 254, 128}};
// CHECK-NEXT: static const float coeffs[4] = {0.5f, 1.0f, -2.25f, 3.0f};
// CHECK-NEXT: static const ap_int<16> splat[3] = {-7, -7, -7};
// CHECK-NEXT: static const ap_uint<32> scalar[1] = {42};
// CHECK-NEXT: static ap_uint<32> state[4];
// CHECK-NEXT: static const ap_uint<32> zeros[2] = {};
// CHECK-NEXT: ap_uint<64> public_0[2] = {1, 9223372036854775807ull};
// CHECK-EMPTY:
// CHECK-NEXT: float sum(float arg0[4]);
// CHECK-NEXT: float sum_dyn(float arg0[]);
// CHECK-NEXT: void rows(ap_uint<8> arg0[2][3]);

memref.global "private" constant @table : memref<2x3xi8> = dense<[[1, 2, 3], [-1, -2, -128]]>
memref.global "private" constant @coeffs : memref<4xf32> = dense<[0.5, 1.0, -2.25, 3.0]>
memref.global "private" constant @splat : memref<3xsi16> = dense<-7>
memref.global "private" constant @scalar : memref<i32> = dense<42>
memref.global "private" @state : memref<4xi32> = uninitialized
memref.global "private" constant @zeros : memref<2xi32> = uninitialized
memref.global @public : memref<2xi64> = dense<[1, 9223372036854775807]>

// CHECK-LABEL: ap_uint<8> lookup(int arg0, int arg1) {
// CHECK-NEXT:   ap_uint<8> v0 = table[arg0][arg1];
// CHECK-NEXT:   ap_uint<32> v1 = state[arg0];
// CHECK-NEXT:   state[arg1] = v1;
// CHECK-NEXT:   float v2 = sum(const_cast<float *>(coeffs));
// CHECK-NEXT:   float v3 = sum_dyn(const_cast<float *>(coeffs));
// CHECK-NEXT:   rows(const_cast<ap_uint<8> (*)[3]>(table));
// CHECK-NEXT:   return v0;
// CHECK-NEXT: }
func.func @lookup(%i: index, %j: index) -> i8 {
  %t = memref.get_global @table : memref<2x3xi8>
  %v = memref.load %t[%i, %j] : memref<2x3xi8>
  %s = memref.get_global @state : memref<4xi32>
  %x = memref.load %s[%i] : memref<4xi32>
  memref.store %x, %s[%j] : memref<4xi32>
  // Constant globals are passed to functions with a const_cast.
  %c = memref.get_global @coeffs : memref<4xf32>
  %f = func.call @sum(%c) : (memref<4xf32>) -> f32
  %cast = memref.cast %c : memref<4xf32> to memref<?xf32>
  %g = func.call @sum_dyn(%cast) : (memref<?xf32>) -> f32
  %t2 = memref.get_global @table : memref<2x3xi8>
  func.call @rows(%t2) : (memref<2x3xi8>) -> ()
  return %v : i8
}

func.func private @sum(memref<4xf32>) -> f32
func.func private @sum_dyn(memref<?xf32>) -> f32
func.func private @rows(memref<2x3xi8>)
