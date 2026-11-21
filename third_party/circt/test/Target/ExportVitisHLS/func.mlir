// RUN: circt-translate %s --export-vitis-hls | FileCheck %s

// CHECK-LABEL: #include <ap_int.h>
// CHECK-EMPTY:
// CHECK-NEXT: float callee(float arg0);
// CHECK-NEXT: float ext(float arg0);
// CHECK-NEXT: void bad_name();

// Functions called before their definition are forward declared.
// CHECK-LABEL: float caller(float arg0) {
// CHECK-NEXT:   float v0_0 = callee(arg0);
// CHECK-NEXT:   float v1 = ext(v0_0);
// CHECK-NEXT:   bad_name();
// CHECK-NEXT:   return v1;
// CHECK-NEXT: }
func.func @caller(%a: f32) -> f32 {
  %0 = func.call @callee(%a) : (f32) -> f32
  %1 = func.call @ext(%0) : (f32) -> f32
  func.call @"bad.name"() : () -> ()
  return %1 : f32
}

// CHECK-LABEL: float callee(float arg0) {
// CHECK-NEXT:   return arg0;
// CHECK-NEXT: }
func.func @callee(%a: f32) -> f32 {
  return %a : f32
}

func.func private @ext(f32) -> f32

// Names are legalized and must not clash with C++ keywords.
// CHECK-LABEL: void bad_name() {
// CHECK-NEXT: }
func.func @"bad.name"() {
  return
}

// CHECK-LABEL: void int_0() {
// CHECK-NEXT: }
func.func @int() {
  return
}

// CHECK-LABEL: void v0() {
// CHECK-NEXT: }
func.func @v0() {
  return
}

// CHECK-LABEL: ap_uint<32> uses_v0(ap_uint<32> arg0) {
// CHECK-NEXT:   v0();
// CHECK-NEXT:   ap_uint<32> v0_0 = arg0 + arg0;
// CHECK-NEXT:   return v0_0;
// CHECK-NEXT: }
func.func @uses_v0(%a: i32) -> i32 {
  func.call @v0() : () -> ()
  %0 = arith.addi %a, %a : i32
  return %0 : i32
}

// Multiple results are returned through reference parameters.
// CHECK-LABEL: void divmod(ap_uint<32> arg0, ap_uint<32> arg1, ap_uint<32> &res0, ap_uint<32> &res1) {
// CHECK-NEXT:   #pragma HLS interface mode=ap_vld port=res0
// CHECK-NEXT:   ap_uint<32> v0_0 = arg0 / arg1;
// CHECK-NEXT:   ap_uint<32> v1 = arg0 % arg1;
// CHECK-NEXT:   res0 = v0_0;
// CHECK-NEXT:   res1 = v1;
// CHECK-NEXT: }
func.func @divmod(%a: i32, %b: i32) -> (i32 {vitis_hls.interface = {mode = "ap_vld"}}, i32) {
  %q = arith.divui %a, %b : i32
  %r = arith.remui %a, %b : i32
  return %q, %r : i32, i32
}

// CHECK-LABEL: void swap_results(float arg0, float arg1, float &res0, float &res1) {
// CHECK-NEXT:   res0 = arg1;
// CHECK-NEXT:   res1 = arg0;
// CHECK-NEXT: }
func.func @swap_results(%a: f32, %b: f32) -> (f32, f32) {
  return %b, %a : f32, f32
}

// CHECK-LABEL: ap_uint<32> use_divmod(ap_uint<32> arg0) {
// CHECK-NEXT:   ap_uint<32> v0_0 = 7;
// CHECK-NEXT:   ap_uint<32> v1;
// CHECK-NEXT:   ap_uint<32> v2;
// CHECK-NEXT:   divmod(arg0, v0_0, v1, v2);
// CHECK-NEXT:   ap_uint<32> v3 = v1 + v2;
// CHECK-NEXT:   return v3;
// CHECK-NEXT: }
func.func @use_divmod(%a: i32) -> i32 {
  %c7 = arith.constant 7 : i32
  %q, %r = func.call @divmod(%a, %c7) : (i32, i32) -> (i32, i32)
  %s = arith.addi %q, %r : i32
  return %s : i32
}
