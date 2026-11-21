// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-EMPTY:
// CHECK-NEXT: void sink(ap_uint<32> arg0);

// CHECK-LABEL: ap_uint<32> sum(int arg0) {
// CHECK-NEXT:   int v0 = 0;
// CHECK-NEXT:   int v1 = 1;
// CHECK-NEXT:   ap_uint<32> v2 = 0;
// CHECK-NEXT:   ap_uint<32> v3 = v2;
// CHECK-NEXT:   for (int v4 = v0; v4 < arg0; v4 += v1) {
// CHECK-NEXT:     ap_uint<32> v5 = ap_uint<32>(v4);
// CHECK-NEXT:     ap_uint<32> v6 = v3 + v5;
// CHECK-NEXT:     v3 = v6;
// CHECK-NEXT:   }
// CHECK-NEXT:   return v3;
// CHECK-NEXT: }
func.func @sum(%n: index) -> i32 {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %zero = arith.constant 0 : i32
  %r = scf.for %i = %c0 to %n step %c1 iter_args(%acc = %zero) -> (i32) {
    %ii = arith.index_cast %i : index to i32
    %next = arith.addi %acc, %ii : i32
    scf.yield %next : i32
  }
  return %r : i32
}

// Swapping loop-carried values goes through temporaries.
// CHECK-LABEL: ap_uint<32> swap(ap_uint<32> arg0, ap_uint<32> arg1) {
// CHECK-NEXT:   int v0 = 0;
// CHECK-NEXT:   int v1 = 4;
// CHECK-NEXT:   int v2 = 1;
// CHECK-NEXT:   ap_uint<32> v3 = arg0;
// CHECK-NEXT:   ap_uint<32> v4 = arg1;
// CHECK-NEXT:   for (int v5 = v0; v5 < v1; v5 += v2) {
// CHECK-NEXT:     ap_uint<32> v6 = v4;
// CHECK-NEXT:     ap_uint<32> v7 = v3;
// CHECK-NEXT:     v3 = v6;
// CHECK-NEXT:     v4 = v7;
// CHECK-NEXT:   }
// CHECK-NEXT:   return v3;
// CHECK-NEXT: }
func.func @swap(%a: i32, %b: i32) -> i32 {
  %c0 = arith.constant 0 : index
  %c4 = arith.constant 4 : index
  %c1 = arith.constant 1 : index
  %r:2 = scf.for %i = %c0 to %c4 step %c1 iter_args(%x = %a, %y = %b) -> (i32, i32) {
    scf.yield %y, %x : i32, i32
  }
  return %r#0 : i32
}

// CHECK-LABEL: void int_loops(ap_uint<16> arg0, ap_uint<16> arg1, ap_uint<16> arg2) {
// CHECK-NEXT:   for (ap_uint<16> v0 = arg0; ap_int<16>(v0) < ap_int<16>(arg1); v0 += arg2) {
// CHECK-NEXT:   }
// CHECK-NEXT:   for (ap_uint<16> v1 = arg0; v1 < arg1; v1 += arg2) {
// CHECK-NEXT:   }
// CHECK-NEXT: }
func.func @int_loops(%lb: i16, %ub: i16, %step: i16) {
  scf.for %i = %lb to %ub step %step : i16 {
  }
  scf.for unsigned %i = %lb to %ub step %step : i16 {
  }
  return
}

// CHECK-LABEL: ap_uint<32> branches(bool arg0, ap_uint<32> arg1, ap_uint<32> arg2) {
// CHECK-NEXT:   ap_uint<32> v0;
// CHECK-NEXT:   if (arg0) {
// CHECK-NEXT:     ap_uint<32> v1 = arg1 + arg2;
// CHECK-NEXT:     v0 = v1;
// CHECK-NEXT:   } else {
// CHECK-NEXT:     v0 = arg2;
// CHECK-NEXT:   }
// CHECK-NEXT:   if (arg0) {
// CHECK-NEXT:     sink(v0);
// CHECK-NEXT:   }
// CHECK-NEXT:   return v0;
// CHECK-NEXT: }
func.func @branches(%c: i1, %a: i32, %b: i32) -> i32 {
  %0 = scf.if %c -> (i32) {
    %1 = arith.addi %a, %b : i32
    scf.yield %1 : i32
  } else {
    scf.yield %b : i32
  }
  scf.if %c {
    func.call @sink(%0) : (i32) -> ()
  }
  return %0 : i32
}

func.func private @sink(i32)

// Count the iterations of the Collatz sequence until reaching 1.
// CHECK-LABEL: ap_uint<32> collatz(ap_uint<32> arg0) {
// CHECK-NEXT:   ap_uint<32> v0 = 0;
// CHECK-NEXT:   ap_uint<32> v1 = 1;
// CHECK-NEXT:   ap_uint<32> v2 = 2;
// CHECK-NEXT:   ap_uint<32> v3 = 3;
// CHECK-NEXT:   ap_uint<32> v4 = arg0;
// CHECK-NEXT:   ap_uint<32> v5 = v0;
// CHECK-NEXT:   ap_uint<32> v6;
// CHECK-NEXT:   ap_uint<32> v7;
// CHECK-NEXT:   while (true) {
// CHECK-NEXT:     #pragma HLS pipeline
// CHECK-NEXT:     bool v8 = v4 != v1;
// CHECK-NEXT:     v6 = v4;
// CHECK-NEXT:     v7 = v5;
// CHECK-NEXT:     if (!v8)
// CHECK-NEXT:       break;
// CHECK-NEXT:     ap_uint<32> v9 = v6 % v2;
// CHECK-NEXT:     bool v10 = v9 == v0;
// CHECK-NEXT:     ap_uint<32> v11;
// CHECK-NEXT:     if (v10) {
// CHECK-NEXT:       ap_uint<32> v12 = v6 / v2;
// CHECK-NEXT:       v11 = v12;
// CHECK-NEXT:     } else {
// CHECK-NEXT:       ap_uint<32> v13 = v6 * v3;
// CHECK-NEXT:       ap_uint<32> v14 = v13 + v1;
// CHECK-NEXT:       v11 = v14;
// CHECK-NEXT:     }
// CHECK-NEXT:     ap_uint<32> v15 = v7 + v1;
// CHECK-NEXT:     v4 = v11;
// CHECK-NEXT:     v5 = v15;
// CHECK-NEXT:   }
// CHECK-NEXT:   return v7;
// CHECK-NEXT: }
func.func @collatz(%n: i32) -> (i32) {
  %c0 = arith.constant 0 : i32
  %c1 = arith.constant 1 : i32
  %c2 = arith.constant 2 : i32
  %c3 = arith.constant 3 : i32
  %r:2 = scf.while (%x = %n, %steps = %c0) : (i32, i32) -> (i32, i32) {
    %done = arith.cmpi ne, %x, %c1 : i32
    scf.condition(%done) %x, %steps : i32, i32
  } do {
  ^bb0(%y: i32, %s: i32):
    %rem = arith.remui %y, %c2 : i32
    %even = arith.cmpi eq, %rem, %c0 : i32
    %next = scf.if %even -> (i32) {
      %h = arith.divui %y, %c2 : i32
      scf.yield %h : i32
    } else {
      %t = arith.muli %y, %c3 : i32
      %u = arith.addi %t, %c1 : i32
      scf.yield %u : i32
    }
    %s1 = arith.addi %s, %c1 : i32
    scf.yield %next, %s1 : i32, i32
  } attributes {vitis_hls.pipeline}
  return %r#1 : i32
}
