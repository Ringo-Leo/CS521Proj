// RUN: circt-translate %s --export-vitis-hls --split-input-file --verify-diagnostics

// expected-error @below {{type 'bf16' cannot be emitted to Vitis HLS C++}}
func.func @bf16(%a: bf16) {
  return
}

// -----

// expected-error @below {{type 'memref<4xi32>' cannot be emitted to Vitis HLS C++}}
func.func @memref_results(%a: memref<4xi32>) -> (memref<4xi32>, i32) {
  %c0 = arith.constant 0 : i32
  return %a, %c0 : memref<4xi32>, i32
}

// -----

// expected-error @below {{memref 'memref<4x?xi32>' with dynamically sized non-leading dimensions cannot be emitted to Vitis HLS C++}}
func.func @dynamic_inner(%a: memref<4x?xi32>) {
  return
}

// -----

func.func @dynamic_alloc(%n: index) {
  // expected-error @below {{dynamically sized memref 'memref<?xi32>' cannot be allocated in Vitis HLS C++, which requires memories to have a static size}}
  %0 = memref.alloc(%n) : memref<?xi32>
  return
}

// -----

func.func @dynamic_dim(%a: memref<?xi32>) -> index {
  %c0 = arith.constant 0 : index
  // expected-error @below {{'memref.dim' op of a dynamically sized dimension cannot be emitted to Vitis HLS C++}}
  %0 = memref.dim %a, %c0 : memref<?xi32>
  return %0 : index
}

// -----

// expected-error @below {{zero-sized memref 'memref<0xi32>' cannot be emitted to Vitis HLS C++}}
func.func @zero_sized(%a: memref<0xi32>) {
  return
}

// -----

// expected-error @below {{with multiple blocks cannot be emitted to Vitis HLS C++}}
func.func @cfg(%c: i1) {
  cf.cond_br %c, ^bb1, ^bb2
^bb1:
  return
^bb2:
  return
}

// -----

func.func @parallel(%a: memref<4xi32>) {
  // expected-error @below {{'affine.parallel' op cannot be emitted to Vitis HLS C++}}
  affine.parallel (%i) = (0) to (4) {
  }
  return
}

// -----

memref.global "private" constant @table : memref<2xi32> = dense<[1, 2]>

func.func @write_constant(%v: i32) {
  %c0 = arith.constant 0 : index
  %0 = memref.get_global @table : memref<2xi32>
  // expected-error @below {{'memref.store' op writes to a constant global}}
  memref.store %v, %0[%c0] : memref<2xi32>
  return
}

// -----

// expected-error @below {{'memref.global' op without an initial value cannot be emitted to Vitis HLS C++}}
memref.global @external : memref<2xi32>

// -----

func.func @unknown_pragma(%n: index) {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  // expected-error @below {{pragma attribute 'vitis_hls.inline' is not supported on 'scf.for'}}
  scf.for %i = %c0 to %n step %c1 {
  } {vitis_hls.inline}
  return
}

// -----

func.func @pragma_on_if(%c: i1) {
  // expected-error @below {{pragma attribute 'vitis_hls.unroll' is not supported on 'scf.if'}}
  scf.if %c {
  } {vitis_hls.unroll}
  return
}

// -----

// expected-error @below {{pragma attribute 'vitis_hls.pipeline' is not supported on 'ext'}}
func.func private @ext() attributes {vitis_hls.pipeline}

// -----

// expected-error @below {{pragma attribute 'vitis_hls.unroll' is not supported on 'func_unroll'}}
func.func @func_unroll() attributes {vitis_hls.unroll} {
  return
}

// -----

func.func @arg_pipeline(
  // expected-error @below {{pragma attribute 'vitis_hls.pipeline' is not supported on argument 0 of 'arg_pipeline'}}
  %a: i32 {vitis_hls.pipeline}) {
  return
}

// -----

func.func @scalar_partition(
  // expected-error @below {{'vitis_hls.array_partition' requires a memref, but got 'i32'}}
  %a: i32 {vitis_hls.array_partition}) {
  return
}

// -----

func.func @no_mode(
  // expected-error @below {{'vitis_hls.interface' must be a dictionary with a 'mode' string}}
  %a: i32 {vitis_hls.interface = {bundle = "gmem"}}) {
  return
}

// -----

// expected-error @below {{'vitis_hls.pipeline' must be a unit or dictionary attribute}}
func.func @not_dict() attributes {vitis_hls.pipeline = 1 : i64} {
  return
}

// -----

// expected-error @below {{option 'style' in 'vitis_hls.pipeline' must be a unit, integer, or identifier string attribute}}
func.func @bad_value() attributes {vitis_hls.pipeline = {style = "flp\n#include <x>"}} {
  return
}

// -----

// expected-error @below {{option 'rewind' in 'vitis_hls.pipeline' must be a unit, integer, or identifier string attribute}}
func.func @bool_value() attributes {vitis_hls.pipeline = {rewind = true}} {
  return
}

// -----

// expected-error @below {{invalid option 'a b' in 'vitis_hls.pipeline'}}
func.func @bad_key() attributes {vitis_hls.pipeline = {"a b"}} {
  return
}

// -----

func.func @alloca_partition() {
  // expected-error @below {{'vitis_hls.array_partition' must be a unit or dictionary attribute}}
  %0 = memref.alloca() {vitis_hls.array_partition = [1 : i64]} : memref<4xi32>
  return
}

// -----

// expected-error @below {{pragma attribute 'vitis_hls.interface' is not supported on result 0 of 'single_result'}}
func.func @single_result() -> (i32 {vitis_hls.interface = {mode = "ap_vld"}}) {
  %0 = arith.constant 0 : i32
  return %0 : i32
}
