// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-EMPTY:
// CHECK-NEXT: void fill(ap_uint<32> arg0[][4]);

// CHECK-LABEL: void copy(ap_uint<32> arg0[4][8], ap_uint<32> arg1[4][8], bool arg2[1]) {
// CHECK-NEXT:   int v0 = 0;
// CHECK-NEXT:   int v1 = 1;
// CHECK-NEXT:   int v2 = 4;
// CHECK-NEXT:   int v3 = 8;
// CHECK-NEXT:   ap_uint<32> v4[8];
// CHECK-NEXT:   bool v5 = arg2[0];
// CHECK-NEXT:   for (int v6 = v0; v6 < v2; v6 += v1) {
// CHECK-NEXT:     for (int v7 = v0; v7 < v3; v7 += v1) {
// CHECK-NEXT:       ap_uint<32> v8 = arg0[v6][v7];
// CHECK-NEXT:       v4[v7] = v8;
// CHECK-NEXT:     }
// CHECK-NEXT:     for (int v9 = v0; v9 < v3; v9 += v1) {
// CHECK-NEXT:       ap_uint<32> v10 = v4[v9];
// CHECK-NEXT:       arg1[v6][v9] = v10;
// CHECK-NEXT:     }
// CHECK-NEXT:   }
// CHECK-NEXT:   float v11[2];
// CHECK-NEXT:   arg2[0] = v5;
// CHECK-NEXT: }
func.func @copy(%src: memref<4x8xi32>, %dst: memref<4x8xi32>, %s: memref<i1>) {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c4 = arith.constant 4 : index
  %c8 = arith.constant 8 : index
  %buf = memref.alloca() : memref<8xi32>
  %flag = memref.load %s[] : memref<i1>
  scf.for %i = %c0 to %c4 step %c1 {
    scf.for %j = %c0 to %c8 step %c1 {
      %v = memref.load %src[%i, %j] : memref<4x8xi32>
      memref.store %v, %buf[%j] : memref<8xi32>
    }
    scf.for %j = %c0 to %c8 step %c1 {
      %v = memref.load %buf[%j] : memref<8xi32>
      memref.store %v, %dst[%i, %j] : memref<4x8xi32>
    }
  }
  %tmp = memref.alloc() : memref<2xf32>
  memref.dealloc %tmp : memref<2xf32>
  memref.store %flag, %s[] : memref<i1>
  return
}

// Dynamically sized leading dimensions are emitted as unsized array dimensions.
// CHECK-LABEL: int dynamic(ap_uint<32> arg0[][4], int arg1) {
// CHECK-NEXT:   #pragma HLS interface mode=m_axi port=arg0 depth=64
// CHECK-NEXT:   int v0 = 0;
// CHECK-NEXT:   int v1 = 1;
// CHECK-NEXT:   int v2 = 4;
// CHECK-NEXT:   for (int v3 = v0; v3 < arg1; v3 += v1) {
// CHECK-NEXT:     for (int v4 = v0; v4 < v2; v4 += v1) {
// CHECK-NEXT:       ap_uint<32> v5 = arg0[v3][v4];
// CHECK-NEXT:       ap_uint<32> v6 = v5 + v5;
// CHECK-NEXT:       arg0[v3][v4] = v6;
// CHECK-NEXT:     }
// CHECK-NEXT:   }
// CHECK-NEXT:   ap_uint<32> v7[2][4];
// CHECK-NEXT:   fill(v7);
// CHECK-NEXT:   return v2;
// CHECK-NEXT: }
func.func @dynamic(%a: memref<?x4xi32> {vitis_hls.interface = {mode = "m_axi", depth = 64 : i64}}, %n: index) -> index {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c4 = memref.dim %a, %c1 : memref<?x4xi32>
  scf.for %i = %c0 to %n step %c1 {
    scf.for %j = %c0 to %c4 step %c1 {
      %v = memref.load %a[%i, %j] : memref<?x4xi32>
      %w = arith.addi %v, %v : i32
      memref.store %w, %a[%i, %j] : memref<?x4xi32>
    }
  }
  %buf = memref.alloca() : memref<2x4xi32>
  %cast = memref.cast %buf : memref<2x4xi32> to memref<?x4xi32>
  func.call @fill(%cast) : (memref<?x4xi32>) -> ()
  return %c4 : index
}

func.func private @fill(memref<?x4xi32>)
