module {
  func.func @circt_loop_0(%arg0: memref<4096xf32>, %arg1: memref<4096xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %5 = arith.extf %4 : f32 to f64
        %c4096_1 = arith.constant 4096 : index
        %6 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg2, %c128_2 : index
        %8 = arith.addi %6, %7 : index
        %9 = arith.addi %8, %arg3 : index
        memref.store %5, %arg1[%9] : memref<4096xf64>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_1(%arg0: f64, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg2 : index
      %2 = arith.addi %1, %c0 : index
      memref.store %arg0, %arg1[%2] : memref<32xf64>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_2(%arg0: memref<4096xf64>, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf64>
        %9 = arith.addf %4, %8 : f64
        %c32_2 = arith.constant 32 : index
        %10 = arith.muli %c0, %c32_2 : index
        %11 = arith.addi %10, %arg2 : index
        %12 = arith.addi %11, %c0 : index
        memref.store %9, %arg1[%12] : memref<32xf64>
      } {vitis_hls.pipeline = {II = 12 : i64}}
    }
    return
  }
  func.func @circt_loop_3(%arg0: memref<32xf64>, %arg1: f64, %arg2: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf64>
      %4 = arith.divf %3, %arg1 : f64
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg3 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg2[%7] : memref<32xf64>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_4(%arg0: memref<4096xf64>, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf64>
        %9 = arith.subf %4, %8 : f64
        %c4096_2 = arith.constant 4096 : index
        %10 = arith.muli %c0, %c4096_2 : index
        %c128_3 = arith.constant 128 : index
        %11 = arith.muli %arg2, %c128_3 : index
        %12 = arith.addi %10, %11 : index
        %13 = arith.addi %12, %arg3 : index
        memref.store %9, %arg0[%13] : memref<4096xf64>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_5(%arg0: memref<4096xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg1 = %c0 to %c32 step %c1 {
      scf.for %arg2 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg1, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg2 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %5 = arith.mulf %4, %4 : f64
        %c4096_1 = arith.constant 4096 : index
        %6 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg1, %c128_2 : index
        %8 = arith.addi %6, %7 : index
        %9 = arith.addi %8, %arg2 : index
        memref.store %5, %arg0[%9] : memref<4096xf64>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_6(%arg0: memref<4096xf64>, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf64>
        %9 = arith.addf %4, %8 : f64
        %c32_2 = arith.constant 32 : index
        %10 = arith.muli %c0, %c32_2 : index
        %11 = arith.addi %10, %arg2 : index
        %12 = arith.addi %11, %c0 : index
        memref.store %9, %arg1[%12] : memref<32xf64>
      } {vitis_hls.pipeline = {II = 12 : i64}}
    }
    return
  }
  func.func @circt_loop_7(%arg0: memref<32xf64>, %arg1: f64, %arg2: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf64>
      %4 = arith.divf %3, %arg1 : f64
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg3 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg2[%7] : memref<32xf64>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_8(%arg0: memref<32xf64>, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg2 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf64>
      %4 = arith.truncf %3 : f64 to f32
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg2 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg1[%7] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_9(%arg0: f32, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg2 : index
      %2 = arith.addi %1, %c0 : index
      memref.store %arg0, %arg1[%2] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_10(%arg0: memref<4096xf32>, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf32>
        %9 = arith.addf %4, %8 : f32
        %c32_2 = arith.constant 32 : index
        %10 = arith.muli %c0, %c32_2 : index
        %11 = arith.addi %10, %arg2 : index
        %12 = arith.addi %11, %c0 : index
        memref.store %9, %arg1[%12] : memref<32xf32>
      } {vitis_hls.pipeline = {II = 12 : i64}}
    }
    return
  }
  func.func @circt_loop_11(%arg0: memref<32xf32>, %arg1: f32, %arg2: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf32>
      %4 = arith.divf %3, %arg1 : f32
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg3 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg2[%7] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_12(%arg0: memref<32xf32>, %arg1: f64, %arg2: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf32>
      %4 = arith.truncf %arg1 : f64 to f32
      %5 = arith.addf %3, %4 : f32
      %c32_1 = arith.constant 32 : index
      %6 = arith.muli %c0, %c32_1 : index
      %7 = arith.addi %6, %arg3 : index
      %8 = arith.addi %7, %c0 : index
      memref.store %5, %arg2[%8] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_13(%arg0: memref<4096xf32>, %arg1: memref<32xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg3, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg4 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg3 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf32>
        %9 = arith.subf %4, %8 : f32
        %c4096_2 = arith.constant 4096 : index
        %10 = arith.muli %c0, %c4096_2 : index
        %c128_3 = arith.constant 128 : index
        %11 = arith.muli %arg3, %c128_3 : index
        %12 = arith.addi %10, %11 : index
        %13 = arith.addi %12, %arg4 : index
        memref.store %9, %arg2[%13] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_14(%arg0: memref<4096xf32>, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf32>
        %9 = arith.mulf %4, %8 : f32
        %c4096_2 = arith.constant 4096 : index
        %10 = arith.muli %c0, %c4096_2 : index
        %c128_3 = arith.constant 128 : index
        %11 = arith.muli %arg2, %c128_3 : index
        %12 = arith.addi %10, %11 : index
        %13 = arith.addi %12, %arg3 : index
        memref.store %9, %arg0[%13] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_15(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %5 = memref.load %arg1[%arg3] : memref<128xf32>
        %6 = arith.mulf %4, %5 : f32
        %c4096_1 = arith.constant 4096 : index
        %7 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %8 = arith.muli %arg2, %c128_2 : index
        %9 = arith.addi %7, %8 : index
        %10 = arith.addi %9, %arg3 : index
        memref.store %6, %arg0[%10] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_16(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %5 = memref.load %arg1[%arg3] : memref<128xf32>
        %6 = arith.addf %4, %5 : f32
        %c4096_1 = arith.constant 4096 : index
        %7 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %8 = arith.muli %arg2, %c128_2 : index
        %9 = arith.addi %7, %8 : index
        %10 = arith.addi %9, %arg3 : index
        memref.store %6, %arg0[%10] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_17(%arg0: memref<16384xf32>, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c128 = arith.constant 128 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c128 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg3, %c128_0 : index
        %1 = arith.addi %0, %arg2 : index
        %2 = memref.load %arg0[%1] : memref<16384xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        memref.store %2, %arg1[%4] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_18(%arg0: f32, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg2, %c128_0 : index
        %1 = arith.addi %0, %arg3 : index
        memref.store %arg0, %arg1[%1] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_19(%arg0: memref<4096xf32>, %arg1: memref<16384xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        scf.for %arg5 = %c0 to %c128 step %c1 {
          %c128_0 = arith.constant 128 : index
          %0 = arith.muli %arg3, %c128_0 : index
          %1 = arith.addi %0, %arg5 : index
          %2 = memref.load %arg0[%1] : memref<4096xf32>
          %c128_1 = arith.constant 128 : index
          %3 = arith.muli %arg5, %c128_1 : index
          %4 = arith.addi %3, %arg4 : index
          %5 = memref.load %arg1[%4] : memref<16384xf32>
          %c128_2 = arith.constant 128 : index
          %6 = arith.muli %arg3, %c128_2 : index
          %7 = arith.addi %6, %arg4 : index
          %8 = memref.load %arg2[%7] : memref<4096xf32>
          %9 = arith.mulf %2, %5 : f32
          %10 = arith.addf %8, %9 : f32
          %c128_3 = arith.constant 128 : index
          %11 = arith.muli %arg3, %c128_3 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %10, %arg2[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_20(%arg0: memref<128xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %0 = memref.load %arg0[%arg3] : memref<128xf32>
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %1, %arg3 : index
        memref.store %0, %arg1[%2] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_21(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg2, %c128_0 : index
        %1 = arith.addi %0, %arg3 : index
        %2 = memref.load %arg0[%1] : memref<4096xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        %5 = memref.load %arg1[%4] : memref<4096xf32>
        %6 = arith.addf %2, %5 : f32
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg2, %c128_2 : index
        %8 = arith.addi %7, %arg3 : index
        memref.store %6, %arg1[%8] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_22(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c128 = arith.constant 128 : index
          %1 = arith.muli %arg3, %c128 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg2, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg4 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c4096_1 = arith.constant 4096 : index
          %7 = arith.muli %c0, %c4096_1 : index
          %c1024 = arith.constant 1024 : index
          %8 = arith.muli %arg2, %c1024 : index
          %9 = arith.addi %7, %8 : index
          %c32_2 = arith.constant 32 : index
          %10 = arith.muli %arg3, %c32_2 : index
          %11 = arith.addi %9, %10 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %6, %arg1[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_23(%arg0: memref<16384xf32>, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c128 = arith.constant 128 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c128 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg3, %c128_0 : index
        %1 = arith.addi %0, %arg2 : index
        %2 = memref.load %arg0[%1] : memref<16384xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        memref.store %2, %arg1[%4] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_24(%arg0: memref<4096xf32>, %arg1: memref<16384xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        scf.for %arg5 = %c0 to %c128 step %c1 {
          %c128_0 = arith.constant 128 : index
          %0 = arith.muli %arg3, %c128_0 : index
          %1 = arith.addi %0, %arg5 : index
          %2 = memref.load %arg0[%1] : memref<4096xf32>
          %c128_1 = arith.constant 128 : index
          %3 = arith.muli %arg5, %c128_1 : index
          %4 = arith.addi %3, %arg4 : index
          %5 = memref.load %arg1[%4] : memref<16384xf32>
          %c128_2 = arith.constant 128 : index
          %6 = arith.muli %arg3, %c128_2 : index
          %7 = arith.addi %6, %arg4 : index
          %8 = memref.load %arg2[%7] : memref<4096xf32>
          %9 = arith.mulf %2, %5 : f32
          %10 = arith.addf %8, %9 : f32
          %c128_3 = arith.constant 128 : index
          %11 = arith.muli %arg3, %c128_3 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %10, %arg2[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_25(%arg0: memref<128xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %0 = memref.load %arg0[%arg3] : memref<128xf32>
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %1, %arg3 : index
        memref.store %0, %arg1[%2] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_26(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg3, %c128_0 : index
        %1 = arith.addi %0, %arg4 : index
        %2 = memref.load %arg0[%1] : memref<4096xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg3, %c128_1 : index
        %4 = arith.addi %3, %arg4 : index
        %5 = memref.load %arg1[%4] : memref<4096xf32>
        %6 = arith.addf %2, %5 : f32
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg3, %c128_2 : index
        %8 = arith.addi %7, %arg4 : index
        memref.store %6, %arg2[%8] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_27(%arg0: memref<16384xf32>, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c128 = arith.constant 128 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c128 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg3, %c128_0 : index
        %1 = arith.addi %0, %arg2 : index
        %2 = memref.load %arg0[%1] : memref<16384xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        memref.store %2, %arg1[%4] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_28(%arg0: memref<4096xf32>, %arg1: memref<16384xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        scf.for %arg5 = %c0 to %c128 step %c1 {
          %c128_0 = arith.constant 128 : index
          %0 = arith.muli %arg3, %c128_0 : index
          %1 = arith.addi %0, %arg5 : index
          %2 = memref.load %arg0[%1] : memref<4096xf32>
          %c128_1 = arith.constant 128 : index
          %3 = arith.muli %arg5, %c128_1 : index
          %4 = arith.addi %3, %arg4 : index
          %5 = memref.load %arg1[%4] : memref<16384xf32>
          %c128_2 = arith.constant 128 : index
          %6 = arith.muli %arg3, %c128_2 : index
          %7 = arith.addi %6, %arg4 : index
          %8 = memref.load %arg2[%7] : memref<4096xf32>
          %9 = arith.mulf %2, %5 : f32
          %10 = arith.addf %8, %9 : f32
          %c128_3 = arith.constant 128 : index
          %11 = arith.muli %arg3, %c128_3 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %10, %arg2[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_29(%arg0: memref<128xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %0 = memref.load %arg0[%arg3] : memref<128xf32>
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %1, %arg3 : index
        memref.store %0, %arg1[%2] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_30(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg2, %c128_0 : index
        %1 = arith.addi %0, %arg3 : index
        %2 = memref.load %arg0[%1] : memref<4096xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        %5 = memref.load %arg1[%4] : memref<4096xf32>
        %6 = arith.addf %2, %5 : f32
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg2, %c128_2 : index
        %8 = arith.addi %7, %arg3 : index
        memref.store %6, %arg1[%8] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_31(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c128 = arith.constant 128 : index
          %1 = arith.muli %arg3, %c128 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg2, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg4 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c4096_1 = arith.constant 4096 : index
          %7 = arith.muli %c0, %c4096_1 : index
          %c1024 = arith.constant 1024 : index
          %8 = arith.muli %arg2, %c1024 : index
          %9 = arith.addi %7, %8 : index
          %c32_2 = arith.constant 32 : index
          %10 = arith.muli %arg3, %c32_2 : index
          %11 = arith.addi %9, %10 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %6, %arg1[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_32(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c128 = arith.constant 128 : index
          %1 = arith.muli %arg4, %c128 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg2, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg3 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c4096_1 = arith.constant 4096 : index
          %7 = arith.muli %c0, %c4096_1 : index
          %c1024 = arith.constant 1024 : index
          %8 = arith.muli %arg2, %c1024 : index
          %9 = arith.addi %7, %8 : index
          %c32_2 = arith.constant 32 : index
          %10 = arith.muli %arg3, %c32_2 : index
          %11 = arith.addi %9, %10 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %6, %arg1[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_33(%arg0: f32, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c1024 = arith.constant 1024 : index
          %0 = arith.muli %arg2, %c1024 : index
          %c32_0 = arith.constant 32 : index
          %1 = arith.muli %arg3, %c32_0 : index
          %2 = arith.addi %0, %1 : index
          %3 = arith.addi %2, %arg4 : index
          memref.store %arg0, %arg1[%3] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_34(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg3 = %c0 to %c4 step %c1 {
      scf.for %arg4 = %c0 to %c32 step %c1 {
        scf.for %arg5 = %c0 to %c32 step %c1 {
          scf.for %arg6 = %c0 to %c32 step %c1 {
            %c1024 = arith.constant 1024 : index
            %0 = arith.muli %arg3, %c1024 : index
            %c32_0 = arith.constant 32 : index
            %1 = arith.muli %arg4, %c32_0 : index
            %2 = arith.addi %0, %1 : index
            %3 = arith.addi %2, %arg6 : index
            %4 = memref.load %arg0[%3] : memref<4096xf32>
            %c1024_1 = arith.constant 1024 : index
            %5 = arith.muli %arg3, %c1024_1 : index
            %c32_2 = arith.constant 32 : index
            %6 = arith.muli %arg6, %c32_2 : index
            %7 = arith.addi %5, %6 : index
            %8 = arith.addi %7, %arg5 : index
            %9 = memref.load %arg1[%8] : memref<4096xf32>
            %c1024_3 = arith.constant 1024 : index
            %10 = arith.muli %arg3, %c1024_3 : index
            %c32_4 = arith.constant 32 : index
            %11 = arith.muli %arg4, %c32_4 : index
            %12 = arith.addi %10, %11 : index
            %13 = arith.addi %12, %arg5 : index
            %14 = memref.load %arg2[%13] : memref<4096xf32>
            %15 = arith.mulf %4, %9 : f32
            %16 = arith.addf %14, %15 : f32
            %c1024_5 = arith.constant 1024 : index
            %17 = arith.muli %arg3, %c1024_5 : index
            %c32_6 = arith.constant 32 : index
            %18 = arith.muli %arg4, %c32_6 : index
            %19 = arith.addi %17, %18 : index
            %20 = arith.addi %19, %arg5 : index
            memref.store %16, %arg2[%20] : memref<4096xf32>
          } {vitis_hls.pipeline = {II = 12 : i64}}
        }
      }
    }
    return
  }
  func.func @circt_loop_35(%arg0: memref<4096xf32>, %arg1: f64, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg3 = %c0 to %c4 step %c1 {
      scf.for %arg4 = %c0 to %c32 step %c1 {
        scf.for %arg5 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c1024 = arith.constant 1024 : index
          %1 = arith.muli %arg3, %c1024 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg4, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg5 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %7 = arith.truncf %arg1 : f64 to f32
          %8 = arith.divf %6, %7 : f32
          %c4096_1 = arith.constant 4096 : index
          %9 = arith.muli %c0, %c4096_1 : index
          %c1024_2 = arith.constant 1024 : index
          %10 = arith.muli %arg3, %c1024_2 : index
          %11 = arith.addi %9, %10 : index
          %c32_3 = arith.constant 32 : index
          %12 = arith.muli %arg4, %c32_3 : index
          %13 = arith.addi %11, %12 : index
          %14 = arith.addi %13, %arg5 : index
          memref.store %8, %arg2[%14] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_36(%arg0: f32, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        %c128 = arith.constant 128 : index
        %0 = arith.muli %c0, %c128 : index
        %c32_0 = arith.constant 32 : index
        %1 = arith.muli %arg2, %c32_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        memref.store %arg0, %arg1[%3] : memref<128xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_37(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c1024 = arith.constant 1024 : index
          %1 = arith.muli %arg2, %c1024 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg3, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg4 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c128 = arith.constant 128 : index
          %7 = arith.muli %c0, %c128 : index
          %c32_1 = arith.constant 32 : index
          %8 = arith.muli %arg2, %c32_1 : index
          %9 = arith.addi %7, %8 : index
          %10 = arith.addi %9, %arg3 : index
          %11 = arith.addi %10, %c0 : index
          %12 = memref.load %arg1[%11] : memref<128xf32>
          %13 = arith.subf %6, %12 : f32
          %c4096_2 = arith.constant 4096 : index
          %14 = arith.muli %c0, %c4096_2 : index
          %c1024_3 = arith.constant 1024 : index
          %15 = arith.muli %arg2, %c1024_3 : index
          %16 = arith.addi %14, %15 : index
          %c32_4 = arith.constant 32 : index
          %17 = arith.muli %arg3, %c32_4 : index
          %18 = arith.addi %16, %17 : index
          %19 = arith.addi %18, %arg4 : index
          memref.store %13, %arg0[%19] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_38(%arg0: f32, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        %c128 = arith.constant 128 : index
        %0 = arith.muli %c0, %c128 : index
        %c32_0 = arith.constant 32 : index
        %1 = arith.muli %arg2, %c32_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = arith.addi %3, %c0 : index
        memref.store %arg0, %arg1[%4] : memref<128xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_39(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c1024 = arith.constant 1024 : index
          %1 = arith.muli %arg2, %c1024 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg3, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg4 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c128 = arith.constant 128 : index
          %7 = arith.muli %c0, %c128 : index
          %c32_1 = arith.constant 32 : index
          %8 = arith.muli %arg2, %c32_1 : index
          %9 = arith.addi %7, %8 : index
          %10 = arith.addi %9, %arg3 : index
          %11 = arith.addi %10, %c0 : index
          %12 = memref.load %arg1[%11] : memref<128xf32>
          %13 = arith.addf %6, %12 : f32
          %c128_2 = arith.constant 128 : index
          %14 = arith.muli %c0, %c128_2 : index
          %c32_3 = arith.constant 32 : index
          %15 = arith.muli %arg2, %c32_3 : index
          %16 = arith.addi %14, %15 : index
          %17 = arith.addi %16, %arg3 : index
          %18 = arith.addi %17, %c0 : index
          memref.store %13, %arg1[%18] : memref<128xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_40(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg2 = %c0 to %c4 step %c1 {
      scf.for %arg3 = %c0 to %c32 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c1024 = arith.constant 1024 : index
          %1 = arith.muli %arg2, %c1024 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg3, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg4 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c128 = arith.constant 128 : index
          %7 = arith.muli %c0, %c128 : index
          %c32_1 = arith.constant 32 : index
          %8 = arith.muli %arg2, %c32_1 : index
          %9 = arith.addi %7, %8 : index
          %10 = arith.addi %9, %arg3 : index
          %11 = arith.addi %10, %c0 : index
          %12 = memref.load %arg1[%11] : memref<128xf32>
          %13 = arith.divf %6, %12 : f32
          %c4096_2 = arith.constant 4096 : index
          %14 = arith.muli %c0, %c4096_2 : index
          %c1024_3 = arith.constant 1024 : index
          %15 = arith.muli %arg2, %c1024_3 : index
          %16 = arith.addi %14, %15 : index
          %c32_4 = arith.constant 32 : index
          %17 = arith.muli %arg3, %c32_4 : index
          %18 = arith.addi %16, %17 : index
          %19 = arith.addi %18, %arg4 : index
          memref.store %13, %arg0[%19] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_41(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c4 = arith.constant 4 : index
    %c1 = arith.constant 1 : index
    %c32 = arith.constant 32 : index
    scf.for %arg3 = %c0 to %c4 step %c1 {
      scf.for %arg4 = %c0 to %c32 step %c1 {
        scf.for %arg5 = %c0 to %c32 step %c1 {
          scf.for %arg6 = %c0 to %c32 step %c1 {
            %c1024 = arith.constant 1024 : index
            %0 = arith.muli %arg3, %c1024 : index
            %c32_0 = arith.constant 32 : index
            %1 = arith.muli %arg4, %c32_0 : index
            %2 = arith.addi %0, %1 : index
            %3 = arith.addi %2, %arg6 : index
            %4 = memref.load %arg0[%3] : memref<4096xf32>
            %c1024_1 = arith.constant 1024 : index
            %5 = arith.muli %arg3, %c1024_1 : index
            %c32_2 = arith.constant 32 : index
            %6 = arith.muli %arg6, %c32_2 : index
            %7 = arith.addi %5, %6 : index
            %8 = arith.addi %7, %arg5 : index
            %9 = memref.load %arg1[%8] : memref<4096xf32>
            %c1024_3 = arith.constant 1024 : index
            %10 = arith.muli %arg3, %c1024_3 : index
            %c32_4 = arith.constant 32 : index
            %11 = arith.muli %arg4, %c32_4 : index
            %12 = arith.addi %10, %11 : index
            %13 = arith.addi %12, %arg5 : index
            %14 = memref.load %arg2[%13] : memref<4096xf32>
            %15 = arith.mulf %4, %9 : f32
            %16 = arith.addf %14, %15 : f32
            %c1024_5 = arith.constant 1024 : index
            %17 = arith.muli %arg3, %c1024_5 : index
            %c32_6 = arith.constant 32 : index
            %18 = arith.muli %arg4, %c32_6 : index
            %19 = arith.addi %17, %18 : index
            %20 = arith.addi %19, %arg5 : index
            memref.store %16, %arg2[%20] : memref<4096xf32>
          } {vitis_hls.pipeline = {II = 12 : i64}}
        }
      }
    }
    return
  }
  func.func @circt_loop_42(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c4 = arith.constant 4 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c4 step %c1 {
        scf.for %arg4 = %c0 to %c32 step %c1 {
          %c4096 = arith.constant 4096 : index
          %0 = arith.muli %c0, %c4096 : index
          %c1024 = arith.constant 1024 : index
          %1 = arith.muli %arg3, %c1024 : index
          %2 = arith.addi %0, %1 : index
          %c32_0 = arith.constant 32 : index
          %3 = arith.muli %arg2, %c32_0 : index
          %4 = arith.addi %2, %3 : index
          %5 = arith.addi %4, %arg4 : index
          %6 = memref.load %arg0[%5] : memref<4096xf32>
          %c4096_1 = arith.constant 4096 : index
          %7 = arith.muli %c0, %c4096_1 : index
          %c128 = arith.constant 128 : index
          %8 = arith.muli %arg2, %c128 : index
          %9 = arith.addi %7, %8 : index
          %c32_2 = arith.constant 32 : index
          %10 = arith.muli %arg3, %c32_2 : index
          %11 = arith.addi %9, %10 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %6, %arg1[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 1 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_43(%arg0: memref<16384xf32>, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c128 = arith.constant 128 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c128 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg3, %c128_0 : index
        %1 = arith.addi %0, %arg2 : index
        %2 = memref.load %arg0[%1] : memref<16384xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        memref.store %2, %arg1[%4] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_44(%arg0: memref<4096xf32>, %arg1: memref<16384xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        scf.for %arg5 = %c0 to %c128 step %c1 {
          %c128_0 = arith.constant 128 : index
          %0 = arith.muli %arg3, %c128_0 : index
          %1 = arith.addi %0, %arg5 : index
          %2 = memref.load %arg0[%1] : memref<4096xf32>
          %c128_1 = arith.constant 128 : index
          %3 = arith.muli %arg5, %c128_1 : index
          %4 = arith.addi %3, %arg4 : index
          %5 = memref.load %arg1[%4] : memref<16384xf32>
          %c128_2 = arith.constant 128 : index
          %6 = arith.muli %arg3, %c128_2 : index
          %7 = arith.addi %6, %arg4 : index
          %8 = memref.load %arg2[%7] : memref<4096xf32>
          %9 = arith.mulf %2, %5 : f32
          %10 = arith.addf %8, %9 : f32
          %c128_3 = arith.constant 128 : index
          %11 = arith.muli %arg3, %c128_3 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %10, %arg2[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_45(%arg0: memref<128xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %0 = memref.load %arg0[%arg3] : memref<128xf32>
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %1, %arg3 : index
        memref.store %0, %arg1[%2] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_46(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg2, %c128_0 : index
        %1 = arith.addi %0, %arg3 : index
        %2 = memref.load %arg0[%1] : memref<4096xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        %5 = memref.load %arg1[%4] : memref<4096xf32>
        %6 = arith.addf %2, %5 : f32
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg2, %c128_2 : index
        %8 = arith.addi %7, %arg3 : index
        memref.store %6, %arg1[%8] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_47(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg3, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg4 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c4096_1 = arith.constant 4096 : index
        %5 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %6 = arith.muli %arg3, %c128_2 : index
        %7 = arith.addi %5, %6 : index
        %8 = arith.addi %7, %arg4 : index
        %9 = memref.load %arg1[%8] : memref<4096xf32>
        %10 = arith.addf %4, %9 : f32
        %c4096_3 = arith.constant 4096 : index
        %11 = arith.muli %c0, %c4096_3 : index
        %c128_4 = arith.constant 128 : index
        %12 = arith.muli %arg3, %c128_4 : index
        %13 = arith.addi %11, %12 : index
        %14 = arith.addi %13, %arg4 : index
        memref.store %10, %arg2[%14] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_48(%arg0: memref<4096xf32>, %arg1: memref<4096xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %5 = arith.extf %4 : f32 to f64
        %c4096_1 = arith.constant 4096 : index
        %6 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg2, %c128_2 : index
        %8 = arith.addi %6, %7 : index
        %9 = arith.addi %8, %arg3 : index
        memref.store %5, %arg1[%9] : memref<4096xf64>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_49(%arg0: memref<4096xf64>, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf64>
        %9 = arith.addf %4, %8 : f64
        %c32_2 = arith.constant 32 : index
        %10 = arith.muli %c0, %c32_2 : index
        %11 = arith.addi %10, %arg2 : index
        %12 = arith.addi %11, %c0 : index
        memref.store %9, %arg1[%12] : memref<32xf64>
      } {vitis_hls.pipeline = {II = 12 : i64}}
    }
    return
  }
  func.func @circt_loop_50(%arg0: memref<32xf64>, %arg1: f64, %arg2: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf64>
      %4 = arith.divf %3, %arg1 : f64
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg3 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg2[%7] : memref<32xf64>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_51(%arg0: memref<4096xf64>, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf64>
        %9 = arith.subf %4, %8 : f64
        %c4096_2 = arith.constant 4096 : index
        %10 = arith.muli %c0, %c4096_2 : index
        %c128_3 = arith.constant 128 : index
        %11 = arith.muli %arg2, %c128_3 : index
        %12 = arith.addi %10, %11 : index
        %13 = arith.addi %12, %arg3 : index
        memref.store %9, %arg0[%13] : memref<4096xf64>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_52(%arg0: memref<4096xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg1 = %c0 to %c32 step %c1 {
      scf.for %arg2 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg1, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg2 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %5 = arith.mulf %4, %4 : f64
        %c4096_1 = arith.constant 4096 : index
        %6 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg1, %c128_2 : index
        %8 = arith.addi %6, %7 : index
        %9 = arith.addi %8, %arg2 : index
        memref.store %5, %arg0[%9] : memref<4096xf64>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_53(%arg0: memref<4096xf64>, %arg1: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf64>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf64>
        %9 = arith.addf %4, %8 : f64
        %c32_2 = arith.constant 32 : index
        %10 = arith.muli %c0, %c32_2 : index
        %11 = arith.addi %10, %arg2 : index
        %12 = arith.addi %11, %c0 : index
        memref.store %9, %arg1[%12] : memref<32xf64>
      } {vitis_hls.pipeline = {II = 12 : i64}}
    }
    return
  }
  func.func @circt_loop_54(%arg0: memref<32xf64>, %arg1: f64, %arg2: memref<32xf64>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf64>
      %4 = arith.divf %3, %arg1 : f64
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg3 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg2[%7] : memref<32xf64>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_55(%arg0: memref<32xf64>, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg2 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf64>
      %4 = arith.truncf %3 : f64 to f32
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg2 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg1[%7] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_56(%arg0: memref<4096xf32>, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf32>
        %9 = arith.addf %4, %8 : f32
        %c32_2 = arith.constant 32 : index
        %10 = arith.muli %c0, %c32_2 : index
        %11 = arith.addi %10, %arg2 : index
        %12 = arith.addi %11, %c0 : index
        memref.store %9, %arg1[%12] : memref<32xf32>
      } {vitis_hls.pipeline = {II = 12 : i64}}
    }
    return
  }
  func.func @circt_loop_57(%arg0: memref<32xf32>, %arg1: f32, %arg2: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg3 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf32>
      %4 = arith.divf %3, %arg1 : f32
      %c32_1 = arith.constant 32 : index
      %5 = arith.muli %c0, %c32_1 : index
      %6 = arith.addi %5, %arg3 : index
      %7 = arith.addi %6, %c0 : index
      memref.store %4, %arg2[%7] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_58(%arg0: memref<32xf32>, %arg1: f64) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      %c32_0 = arith.constant 32 : index
      %0 = arith.muli %c0, %c32_0 : index
      %1 = arith.addi %0, %arg2 : index
      %2 = arith.addi %1, %c0 : index
      %3 = memref.load %arg0[%2] : memref<32xf32>
      %4 = arith.truncf %arg1 : f64 to f32
      %5 = arith.addf %3, %4 : f32
      %c32_1 = arith.constant 32 : index
      %6 = arith.muli %c0, %c32_1 : index
      %7 = arith.addi %6, %arg2 : index
      %8 = arith.addi %7, %c0 : index
      memref.store %5, %arg0[%8] : memref<32xf32>
    } {vitis_hls.pipeline = {II = 1 : i64}}
    return
  }
  func.func @circt_loop_59(%arg0: memref<4096xf32>, %arg1: memref<32xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg3, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg4 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg3 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf32>
        %9 = arith.subf %4, %8 : f32
        %c4096_2 = arith.constant 4096 : index
        %10 = arith.muli %c0, %c4096_2 : index
        %c128_3 = arith.constant 128 : index
        %11 = arith.muli %arg3, %c128_3 : index
        %12 = arith.addi %10, %11 : index
        %13 = arith.addi %12, %arg4 : index
        memref.store %9, %arg2[%13] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_60(%arg0: memref<4096xf32>, %arg1: memref<32xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c32_1 = arith.constant 32 : index
        %5 = arith.muli %c0, %c32_1 : index
        %6 = arith.addi %5, %arg2 : index
        %7 = arith.addi %6, %c0 : index
        %8 = memref.load %arg1[%7] : memref<32xf32>
        %9 = arith.mulf %4, %8 : f32
        %c4096_2 = arith.constant 4096 : index
        %10 = arith.muli %c0, %c4096_2 : index
        %c128_3 = arith.constant 128 : index
        %11 = arith.muli %arg2, %c128_3 : index
        %12 = arith.addi %10, %11 : index
        %13 = arith.addi %12, %arg3 : index
        memref.store %9, %arg0[%13] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_61(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %5 = memref.load %arg1[%arg3] : memref<128xf32>
        %6 = arith.mulf %4, %5 : f32
        %c4096_1 = arith.constant 4096 : index
        %7 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %8 = arith.muli %arg2, %c128_2 : index
        %9 = arith.addi %7, %8 : index
        %10 = arith.addi %9, %arg3 : index
        memref.store %6, %arg0[%10] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_62(%arg0: memref<4096xf32>, %arg1: memref<128xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg3 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %5 = memref.load %arg1[%arg3] : memref<128xf32>
        %6 = arith.addf %4, %5 : f32
        %c4096_1 = arith.constant 4096 : index
        %7 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %8 = arith.muli %arg2, %c128_2 : index
        %9 = arith.addi %7, %8 : index
        %10 = arith.addi %9, %arg3 : index
        memref.store %6, %arg0[%10] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_63(%arg0: memref<65536xf32>, %arg1: memref<65536xf32>) {
    %c0 = arith.constant 0 : index
    %c128 = arith.constant 128 : index
    %c1 = arith.constant 1 : index
    %c512 = arith.constant 512 : index
    scf.for %arg2 = %c0 to %c128 step %c1 {
      scf.for %arg3 = %c0 to %c512 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg3, %c128_0 : index
        %1 = arith.addi %0, %arg2 : index
        %2 = memref.load %arg0[%1] : memref<65536xf32>
        %c512_1 = arith.constant 512 : index
        %3 = arith.muli %arg2, %c512_1 : index
        %4 = arith.addi %3, %arg3 : index
        memref.store %2, %arg1[%4] : memref<65536xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_64(%arg0: f32, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c512 = arith.constant 512 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c512 step %c1 {
        %c512_0 = arith.constant 512 : index
        %0 = arith.muli %arg2, %c512_0 : index
        %1 = arith.addi %0, %arg3 : index
        memref.store %arg0, %arg1[%1] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_65(%arg0: memref<4096xf32>, %arg1: memref<65536xf32>, %arg2: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c512 = arith.constant 512 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c512 step %c1 {
        scf.for %arg5 = %c0 to %c128 step %c1 {
          %c128_0 = arith.constant 128 : index
          %0 = arith.muli %arg3, %c128_0 : index
          %1 = arith.addi %0, %arg5 : index
          %2 = memref.load %arg0[%1] : memref<4096xf32>
          %c512_1 = arith.constant 512 : index
          %3 = arith.muli %arg5, %c512_1 : index
          %4 = arith.addi %3, %arg4 : index
          %5 = memref.load %arg1[%4] : memref<65536xf32>
          %c512_2 = arith.constant 512 : index
          %6 = arith.muli %arg3, %c512_2 : index
          %7 = arith.addi %6, %arg4 : index
          %8 = memref.load %arg2[%7] : memref<16384xf32>
          %9 = arith.mulf %2, %5 : f32
          %10 = arith.addf %8, %9 : f32
          %c512_3 = arith.constant 512 : index
          %11 = arith.muli %arg3, %c512_3 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %10, %arg2[%12] : memref<16384xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_66(%arg0: memref<512xf32>, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c512 = arith.constant 512 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c512 step %c1 {
        %0 = memref.load %arg0[%arg3] : memref<512xf32>
        %c512_0 = arith.constant 512 : index
        %1 = arith.muli %arg2, %c512_0 : index
        %2 = arith.addi %1, %arg3 : index
        memref.store %0, %arg1[%2] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_67(%arg0: memref<16384xf32>, %arg1: memref<16384xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c512 = arith.constant 512 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c512 step %c1 {
        %c512_0 = arith.constant 512 : index
        %0 = arith.muli %arg2, %c512_0 : index
        %1 = arith.addi %0, %arg3 : index
        %2 = memref.load %arg0[%1] : memref<16384xf32>
        %c512_1 = arith.constant 512 : index
        %3 = arith.muli %arg2, %c512_1 : index
        %4 = arith.addi %3, %arg3 : index
        %5 = memref.load %arg1[%4] : memref<16384xf32>
        %6 = arith.addf %2, %5 : f32
        %c512_2 = arith.constant 512 : index
        %7 = arith.muli %arg2, %c512_2 : index
        %8 = arith.addi %7, %arg3 : index
        memref.store %6, %arg1[%8] : memref<16384xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_68(%arg0: memref<65536xf32>, %arg1: memref<65536xf32>) {
    %c0 = arith.constant 0 : index
    %c512 = arith.constant 512 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c512 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c512_0 = arith.constant 512 : index
        %0 = arith.muli %arg3, %c512_0 : index
        %1 = arith.addi %0, %arg2 : index
        %2 = memref.load %arg0[%1] : memref<65536xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        memref.store %2, %arg1[%4] : memref<65536xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_69(%arg0: memref<16384xf32>, %arg1: memref<65536xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    %c512 = arith.constant 512 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        scf.for %arg5 = %c0 to %c512 step %c1 {
          %c512_0 = arith.constant 512 : index
          %0 = arith.muli %arg3, %c512_0 : index
          %1 = arith.addi %0, %arg5 : index
          %2 = memref.load %arg0[%1] : memref<16384xf32>
          %c128_1 = arith.constant 128 : index
          %3 = arith.muli %arg5, %c128_1 : index
          %4 = arith.addi %3, %arg4 : index
          %5 = memref.load %arg1[%4] : memref<65536xf32>
          %c128_2 = arith.constant 128 : index
          %6 = arith.muli %arg3, %c128_2 : index
          %7 = arith.addi %6, %arg4 : index
          %8 = memref.load %arg2[%7] : memref<4096xf32>
          %9 = arith.mulf %2, %5 : f32
          %10 = arith.addf %8, %9 : f32
          %c128_3 = arith.constant 128 : index
          %11 = arith.muli %arg3, %c128_3 : index
          %12 = arith.addi %11, %arg4 : index
          memref.store %10, %arg2[%12] : memref<4096xf32>
        } {vitis_hls.pipeline = {II = 12 : i64}}
      }
    }
    return
  }
  func.func @circt_loop_70(%arg0: memref<128xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %0 = memref.load %arg0[%arg3] : memref<128xf32>
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg2, %c128_0 : index
        %2 = arith.addi %1, %arg3 : index
        memref.store %0, %arg1[%2] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_71(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg2 = %c0 to %c32 step %c1 {
      scf.for %arg3 = %c0 to %c128 step %c1 {
        %c128_0 = arith.constant 128 : index
        %0 = arith.muli %arg2, %c128_0 : index
        %1 = arith.addi %0, %arg3 : index
        %2 = memref.load %arg0[%1] : memref<4096xf32>
        %c128_1 = arith.constant 128 : index
        %3 = arith.muli %arg2, %c128_1 : index
        %4 = arith.addi %3, %arg3 : index
        %5 = memref.load %arg1[%4] : memref<4096xf32>
        %6 = arith.addf %2, %5 : f32
        %c128_2 = arith.constant 128 : index
        %7 = arith.muli %arg2, %c128_2 : index
        %8 = arith.addi %7, %arg3 : index
        memref.store %6, %arg1[%8] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
  func.func @circt_loop_72(%arg0: memref<4096xf32>, %arg1: memref<4096xf32>, %arg2: memref<4096xf32>) {
    %c0 = arith.constant 0 : index
    %c32 = arith.constant 32 : index
    %c1 = arith.constant 1 : index
    %c128 = arith.constant 128 : index
    scf.for %arg3 = %c0 to %c32 step %c1 {
      scf.for %arg4 = %c0 to %c128 step %c1 {
        %c4096 = arith.constant 4096 : index
        %0 = arith.muli %c0, %c4096 : index
        %c128_0 = arith.constant 128 : index
        %1 = arith.muli %arg3, %c128_0 : index
        %2 = arith.addi %0, %1 : index
        %3 = arith.addi %2, %arg4 : index
        %4 = memref.load %arg0[%3] : memref<4096xf32>
        %c4096_1 = arith.constant 4096 : index
        %5 = arith.muli %c0, %c4096_1 : index
        %c128_2 = arith.constant 128 : index
        %6 = arith.muli %arg3, %c128_2 : index
        %7 = arith.addi %5, %6 : index
        %8 = arith.addi %7, %arg4 : index
        %9 = memref.load %arg1[%8] : memref<4096xf32>
        %10 = arith.addf %4, %9 : f32
        %c4096_3 = arith.constant 4096 : index
        %11 = arith.muli %c0, %c4096_3 : index
        %c128_4 = arith.constant 128 : index
        %12 = arith.muli %arg3, %c128_4 : index
        %13 = arith.addi %11, %12 : index
        %14 = arith.addi %13, %arg4 : index
        memref.store %10, %arg2[%14] : memref<4096xf32>
      } {vitis_hls.pipeline = {II = 1 : i64}}
    }
    return
  }
}
