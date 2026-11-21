// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>

// CHECK-LABEL: void vadd(ap_uint<32> arg0[1024], ap_uint<32> arg1[1024], ap_uint<32> arg2[1024], int arg3) {
// CHECK-NEXT:   #pragma HLS interface mode=m_axi port=arg0 bundle=gmem0 depth=1024 offset=slave
// CHECK-NEXT:   #pragma HLS interface mode=m_axi port=arg1 bundle=gmem1 depth=1024
// CHECK-NEXT:   #pragma HLS interface mode=m_axi port=arg2 bundle=gmem0 depth=1024
// CHECK-NEXT:   #pragma HLS interface mode=s_axilite port=arg3
// CHECK-NEXT:   #pragma HLS interface mode=s_axilite port=return
// CHECK-NEXT:   int v0 = 0;
// CHECK-NEXT:   int v1 = 1;
// CHECK-NEXT:   int v2 = 16;
// CHECK-NEXT:   ap_uint<32> v3 = 0;
// CHECK-NEXT:   ap_uint<32> v4[16];
// CHECK-NEXT:   #pragma HLS array_partition variable=v4 type=cyclic factor=4 dim=1
// CHECK-NEXT:   for (int v5 = v0; v5 < arg3; v5 += v1) {
// CHECK-NEXT:     #pragma HLS pipeline II=1
// CHECK-NEXT:     ap_uint<32> v6 = arg0[v5];
// CHECK-NEXT:     ap_uint<32> v7 = arg1[v5];
// CHECK-NEXT:     ap_uint<32> v8 = v6 + v7;
// CHECK-NEXT:     arg2[v5] = v8;
// CHECK-NEXT:   }
// CHECK-NEXT:   for (int v9 = v0; v9 < v2; v9 += v1) {
// CHECK-NEXT:     #pragma HLS unroll
// CHECK-NEXT:     v4[v9] = v3;
// CHECK-NEXT:   }
// CHECK-NEXT:   for (int v10 = v0; v10 < v2; v10 += v1) {
// CHECK-NEXT:     #pragma HLS pipeline II=2 rewind
// CHECK-NEXT:     #pragma HLS unroll factor=4 skip_exit_check
// CHECK-NEXT:     ap_uint<32> v11 = v4[v10];
// CHECK-NEXT:     arg2[v10] = v11;
// CHECK-NEXT:   }
// CHECK-NEXT: }
func.func @vadd(
    %a: memref<1024xi32> {vitis_hls.interface = {mode = "m_axi", bundle = "gmem0", depth = 1024 : i64, offset = "slave"}},
    %b: memref<1024xi32> {vitis_hls.interface = {mode = "m_axi", bundle = "gmem1", depth = 1024 : i64}},
    %out: memref<1024xi32> {vitis_hls.interface = {mode = "m_axi", bundle = "gmem0", depth = 1024 : i64}},
    %n: index {vitis_hls.interface = {mode = "s_axilite"}}
) attributes {vitis_hls.interface = {mode = "s_axilite"}} {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c16 = arith.constant 16 : index
  %zero = arith.constant 0 : i32
  %buf = memref.alloca() {vitis_hls.array_partition = {type = "cyclic", factor = 4 : i64, dim = 1 : i64}} : memref<16xi32>
  scf.for %i = %c0 to %n step %c1 {
    %x = memref.load %a[%i] : memref<1024xi32>
    %y = memref.load %b[%i] : memref<1024xi32>
    %z = arith.addi %x, %y : i32
    memref.store %z, %out[%i] : memref<1024xi32>
  } {vitis_hls.pipeline = {II = 1 : i64}}
  scf.for %i = %c0 to %c16 step %c1 {
    memref.store %zero, %buf[%i] : memref<16xi32>
  } {vitis_hls.unroll}
  scf.for %i = %c0 to %c16 step %c1 {
    %v = memref.load %buf[%i] : memref<16xi32>
    memref.store %v, %out[%i] : memref<1024xi32>
  } {vitis_hls.pipeline = {II = 2 : i64, rewind}, vitis_hls.unroll = {factor = 4 : i64, skip_exit_check}}
  return
}

// CHECK-LABEL: float matrix(float arg0[4][8]) {
// CHECK-NEXT:   #pragma HLS array_partition variable=arg0 type=complete dim=1
// CHECK-NEXT:   #pragma HLS array_partition variable=arg0 type=block factor=2 dim=2
// CHECK-NEXT:   #pragma HLS pipeline
// CHECK-NEXT:   int v0 = 0;
// CHECK-NEXT:   float v1 = arg0[v0][v0];
// CHECK-NEXT:   float v2[2];
// CHECK-NEXT:   #pragma HLS array_partition variable=v2
// CHECK-NEXT:   return v1;
// CHECK-NEXT: }
func.func @matrix(%m: memref<4x8xf32> {vitis_hls.array_partition = [{type = "complete", dim = 1 : i64}, {type = "block", factor = 2 : i64, dim = 2 : i64}]}) -> f32 attributes {vitis_hls.pipeline} {
  %c0 = arith.constant 0 : index
  %0 = memref.load %m[%c0, %c0] : memref<4x8xf32>
  %buf = memref.alloc() {vitis_hls.array_partition} : memref<2xf32>
  return %0 : f32
}

// CHECK-LABEL: void no_pipeline() {
// CHECK-NEXT:   #pragma HLS pipeline off
// CHECK-NEXT: }
func.func @no_pipeline() attributes {vitis_hls.pipeline = {off}} {
  return
}
