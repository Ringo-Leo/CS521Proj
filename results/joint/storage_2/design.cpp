#include <cmath>
// CIRCT Ringo-Leo/circt 43a6e66 (Vitis HLS emitter)


void circt_loop_0(float arg0[4096], double arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      double v13 = static_cast<double>(v12);
      int v14 = 4096;
      int v15 = v0 * v14;
      int v16 = 128;
      int v17 = v4 * v16;
      int v18 = v15 + v17;
      int v19 = v18 + v5;
      arg1[v19] = v13;
    }
  }
}

void circt_loop_1(double arg0, double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    arg1[v7] = arg0;
  }
}

void circt_loop_2(double arg0[4096], double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=12
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 + v17;
      int v19 = 32;
      int v20 = v0 * v19;
      int v21 = v20 + v4;
      int v22 = v21 + v0;
      arg1[v22] = v18;
    }
  }
}

void circt_loop_3(double arg0[32], double arg1, double arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    double v8 = arg0[v7];
    double v9 = v8 / arg1;
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg2[v13] = v9;
  }
}

void circt_loop_4(double arg0[4096], double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 - v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v4 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v5;
      arg0[v24] = v18;
    }
  }
}

void circt_loop_5(double arg0[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      double v13 = v12 * v12;
      int v14 = 4096;
      int v15 = v0 * v14;
      int v16 = 128;
      int v17 = v4 * v16;
      int v18 = v15 + v17;
      int v19 = v18 + v5;
      arg0[v19] = v13;
    }
  }
}

void circt_loop_6(double arg0[4096], double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=12
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 + v17;
      int v19 = 32;
      int v20 = v0 * v19;
      int v21 = v20 + v4;
      int v22 = v21 + v0;
      arg1[v22] = v18;
    }
  }
}

void circt_loop_7(double arg0[32], double arg1, double arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    double v8 = arg0[v7];
    double v9 = v8 / arg1;
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg2[v13] = v9;
  }
}

void circt_loop_8(double arg0[32], float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    double v8 = arg0[v7];
    float v9 = static_cast<float>(v8);
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg1[v13] = v9;
  }
}

void circt_loop_9(float arg0, float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    arg1[v7] = arg0;
  }
}

void circt_loop_10(float arg0[4096], float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=12
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      float v17 = arg1[v16];
      float v18 = v12 + v17;
      int v19 = 32;
      int v20 = v0 * v19;
      int v21 = v20 + v4;
      int v22 = v21 + v0;
      arg1[v22] = v18;
    }
  }
}

void circt_loop_11(float arg0[32], float arg1, float arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    float v8 = arg0[v7];
    float v9 = v8 / arg1;
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg2[v13] = v9;
  }
}

void circt_loop_12(float arg0[32], double arg1, float arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    float v8 = arg0[v7];
    float v9 = static_cast<float>(arg1);
    float v10 = v8 + v9;
    int v11 = 32;
    int v12 = v0 * v11;
    int v13 = v12 + v3;
    int v14 = v13 + v0;
    arg2[v14] = v10;
  }
}

void circt_loop_13(float arg0[4096], float arg1[32], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      float v17 = arg1[v16];
      float v18 = v12 - v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v4 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v5;
      arg2[v24] = v18;
    }
  }
}

void circt_loop_14(float arg0[4096], float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      float v17 = arg1[v16];
      float v18 = v12 * v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v4 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v5;
      arg0[v24] = v18;
    }
  }
}

void circt_loop_15(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      float v13 = arg1[v5];
      float v14 = v12 * v13;
      int v15 = 4096;
      int v16 = v0 * v15;
      int v17 = 128;
      int v18 = v4 * v17;
      int v19 = v16 + v18;
      int v20 = v19 + v5;
      arg0[v20] = v14;
    }
  }
}

void circt_loop_16(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      float v13 = arg1[v5];
      float v14 = v12 + v13;
      int v15 = 4096;
      int v16 = v0 * v15;
      int v17 = 128;
      int v18 = v4 * v17;
      int v19 = v16 + v18;
      int v20 = v19 + v5;
      arg0[v20] = v14;
    }
  }
}

void circt_loop_17(float arg0[16384], float arg1[16384]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    for (int v4 = v0; v4 < v1; v4 += v2) {
      #pragma HLS pipeline II=1
      int v5 = 128;
      int v6 = v4 * v5;
      int v7 = v6 + v3;
      float v8 = arg0[v7];
      int v9 = 128;
      int v10 = v3 * v9;
      int v11 = v10 + v4;
      arg1[v11] = v8;
    }
  }
}

void circt_loop_18(float arg0, float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      arg1[v8] = arg0;
    }
  }
}

void circt_loop_19(float arg0[128], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      float v6 = arg0[v5];
      int v7 = 128;
      int v8 = v4 * v7;
      int v9 = v8 + v5;
      arg1[v9] = v6;
    }
  }
}

void circt_loop_20(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      float v9 = arg0[v8];
      int v10 = 128;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      float v13 = arg1[v12];
      float v14 = v9 + v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v16 + v5;
      arg1[v17] = v14;
    }
  }
}

void circt_loop_21(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 128;
        int v10 = v5 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v4 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        int v17 = 4096;
        int v18 = v0 * v17;
        int v19 = 1024;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = 32;
        int v23 = v5 * v22;
        int v24 = v21 + v23;
        int v25 = v24 + v6;
        arg1[v25] = v16;
      }
    }
  }
}

void circt_loop_22(float arg0[16384], float arg1[16384]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    for (int v4 = v0; v4 < v1; v4 += v2) {
      #pragma HLS pipeline II=1
      int v5 = 128;
      int v6 = v4 * v5;
      int v7 = v6 + v3;
      float v8 = arg0[v7];
      int v9 = 128;
      int v10 = v3 * v9;
      int v11 = v10 + v4;
      arg1[v11] = v8;
    }
  }
}

void circt_loop_23(float arg0[128], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      float v6 = arg0[v5];
      int v7 = 128;
      int v8 = v4 * v7;
      int v9 = v8 + v5;
      arg1[v9] = v6;
    }
  }
}

void circt_loop_24(float arg0[4096], float arg1[4096], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      float v9 = arg0[v8];
      int v10 = 128;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      float v13 = arg1[v12];
      float v14 = v9 + v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v16 + v5;
      arg2[v17] = v14;
    }
  }
}

void circt_loop_25(float arg0[16384], float arg1[16384]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    for (int v4 = v0; v4 < v1; v4 += v2) {
      #pragma HLS pipeline II=1
      int v5 = 128;
      int v6 = v4 * v5;
      int v7 = v6 + v3;
      float v8 = arg0[v7];
      int v9 = 128;
      int v10 = v3 * v9;
      int v11 = v10 + v4;
      arg1[v11] = v8;
    }
  }
}

void circt_loop_26(float arg0[128], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      float v6 = arg0[v5];
      int v7 = 128;
      int v8 = v4 * v7;
      int v9 = v8 + v5;
      arg1[v9] = v6;
    }
  }
}

void circt_loop_27(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      float v9 = arg0[v8];
      int v10 = 128;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      float v13 = arg1[v12];
      float v14 = v9 + v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v16 + v5;
      arg1[v17] = v14;
    }
  }
}

void circt_loop_28(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 128;
        int v10 = v5 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v4 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        int v17 = 4096;
        int v18 = v0 * v17;
        int v19 = 1024;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = 32;
        int v23 = v5 * v22;
        int v24 = v21 + v23;
        int v25 = v24 + v6;
        arg1[v25] = v16;
      }
    }
  }
}

void circt_loop_29(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 128;
        int v10 = v6 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v4 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v5;
        float v16 = arg0[v15];
        int v17 = 4096;
        int v18 = v0 * v17;
        int v19 = 1024;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = 32;
        int v23 = v5 * v22;
        int v24 = v21 + v23;
        int v25 = v24 + v6;
        arg1[v25] = v16;
      }
    }
  }
}

void circt_loop_30(float arg0, float arg1[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 1024;
        int v8 = v4 * v7;
        int v9 = 32;
        int v10 = v5 * v9;
        int v11 = v8 + v10;
        int v12 = v11 + v6;
        arg1[v12] = arg0;
      }
    }
  }
}

void circt_loop_31(float arg0[4096], float arg1[4096], float arg2[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        for (int v7 = v0; v7 < v3; v7 += v2) {
          #pragma HLS pipeline II=12
          int v8 = 1024;
          int v9 = v4 * v8;
          int v10 = 32;
          int v11 = v5 * v10;
          int v12 = v9 + v11;
          int v13 = v12 + v7;
          float v14 = arg0[v13];
          int v15 = 1024;
          int v16 = v4 * v15;
          int v17 = 32;
          int v18 = v7 * v17;
          int v19 = v16 + v18;
          int v20 = v19 + v6;
          float v21 = arg1[v20];
          int v22 = 1024;
          int v23 = v4 * v22;
          int v24 = 32;
          int v25 = v5 * v24;
          int v26 = v23 + v25;
          int v27 = v26 + v6;
          float v28 = arg2[v27];
          float v29 = v14 * v21;
          float v30 = v28 + v29;
          int v31 = 1024;
          int v32 = v4 * v31;
          int v33 = 32;
          int v34 = v5 * v33;
          int v35 = v32 + v34;
          int v36 = v35 + v6;
          arg2[v36] = v30;
        }
      }
    }
  }
}

void circt_loop_32(float arg0[4096], double arg1, float arg2[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 1024;
        int v10 = v4 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v5 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        float v17 = static_cast<float>(arg1);
        float v18 = v16 / v17;
        int v19 = 4096;
        int v20 = v0 * v19;
        int v21 = 1024;
        int v22 = v4 * v21;
        int v23 = v20 + v22;
        int v24 = 32;
        int v25 = v5 * v24;
        int v26 = v23 + v25;
        int v27 = v26 + v6;
        arg2[v27] = v18;
      }
    }
  }
}

void circt_loop_33(float arg0, float arg1[128]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v0 * v6;
      int v8 = 32;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      arg1[v11] = arg0;
    }
  }
}

void circt_loop_34(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 1024;
        int v10 = v4 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v5 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        int v17 = 128;
        int v18 = v0 * v17;
        int v19 = 32;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = v21 + v5;
        int v23 = v22 + v0;
        float v24 = arg1[v23];
        float v25 = v16 - v24;
        int v26 = 4096;
        int v27 = v0 * v26;
        int v28 = 1024;
        int v29 = v4 * v28;
        int v30 = v27 + v29;
        int v31 = 32;
        int v32 = v5 * v31;
        int v33 = v30 + v32;
        int v34 = v33 + v6;
        arg0[v34] = v25;
      }
    }
  }
}

void circt_loop_35(float arg0, float arg1[128]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v0 * v6;
      int v8 = 32;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      int v12 = v11 + v0;
      arg1[v12] = arg0;
    }
  }
}

void circt_loop_36(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=12
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 1024;
        int v10 = v4 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v5 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        int v17 = 128;
        int v18 = v0 * v17;
        int v19 = 32;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = v21 + v5;
        int v23 = v22 + v0;
        float v24 = arg1[v23];
        float v25 = v16 + v24;
        int v26 = 128;
        int v27 = v0 * v26;
        int v28 = 32;
        int v29 = v4 * v28;
        int v30 = v27 + v29;
        int v31 = v30 + v5;
        int v32 = v31 + v0;
        arg1[v32] = v25;
      }
    }
  }
}

void circt_loop_37(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 1024;
        int v10 = v4 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v5 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        int v17 = 128;
        int v18 = v0 * v17;
        int v19 = 32;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = v21 + v5;
        int v23 = v22 + v0;
        float v24 = arg1[v23];
        float v25 = v16 / v24;
        int v26 = 4096;
        int v27 = v0 * v26;
        int v28 = 1024;
        int v29 = v4 * v28;
        int v30 = v27 + v29;
        int v31 = 32;
        int v32 = v5 * v31;
        int v33 = v30 + v32;
        int v34 = v33 + v6;
        arg0[v34] = v25;
      }
    }
  }
}

void circt_loop_38(float arg0[4096], float arg1[4096], float arg2[4096]) {
  int v0 = 0;
  int v1 = 4;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        for (int v7 = v0; v7 < v3; v7 += v2) {
          #pragma HLS pipeline II=12
          int v8 = 1024;
          int v9 = v4 * v8;
          int v10 = 32;
          int v11 = v5 * v10;
          int v12 = v9 + v11;
          int v13 = v12 + v7;
          float v14 = arg0[v13];
          int v15 = 1024;
          int v16 = v4 * v15;
          int v17 = 32;
          int v18 = v7 * v17;
          int v19 = v16 + v18;
          int v20 = v19 + v6;
          float v21 = arg1[v20];
          int v22 = 1024;
          int v23 = v4 * v22;
          int v24 = 32;
          int v25 = v5 * v24;
          int v26 = v23 + v25;
          int v27 = v26 + v6;
          float v28 = arg2[v27];
          float v29 = v14 * v21;
          float v30 = v28 + v29;
          int v31 = 1024;
          int v32 = v4 * v31;
          int v33 = 32;
          int v34 = v5 * v33;
          int v35 = v32 + v34;
          int v36 = v35 + v6;
          arg2[v36] = v30;
        }
      }
    }
  }
}

void circt_loop_39(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 4;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v1; v6 += v2) {
        #pragma HLS pipeline II=1
        int v7 = 4096;
        int v8 = v0 * v7;
        int v9 = 1024;
        int v10 = v5 * v9;
        int v11 = v8 + v10;
        int v12 = 32;
        int v13 = v4 * v12;
        int v14 = v11 + v13;
        int v15 = v14 + v6;
        float v16 = arg0[v15];
        int v17 = 4096;
        int v18 = v0 * v17;
        int v19 = 128;
        int v20 = v4 * v19;
        int v21 = v18 + v20;
        int v22 = 32;
        int v23 = v5 * v22;
        int v24 = v21 + v23;
        int v25 = v24 + v6;
        arg1[v25] = v16;
      }
    }
  }
}

void circt_loop_40(float arg0[16384], float arg1[16384]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    for (int v4 = v0; v4 < v1; v4 += v2) {
      #pragma HLS pipeline II=1
      int v5 = 128;
      int v6 = v4 * v5;
      int v7 = v6 + v3;
      float v8 = arg0[v7];
      int v9 = 128;
      int v10 = v3 * v9;
      int v11 = v10 + v4;
      arg1[v11] = v8;
    }
  }
}

void circt_loop_41(float arg0[128], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      float v6 = arg0[v5];
      int v7 = 128;
      int v8 = v4 * v7;
      int v9 = v8 + v5;
      arg1[v9] = v6;
    }
  }
}

void circt_loop_42(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      float v9 = arg0[v8];
      int v10 = 128;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      float v13 = arg1[v12];
      float v14 = v9 + v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v16 + v5;
      arg1[v17] = v14;
    }
  }
}

void circt_loop_43(float arg0[4096], float arg1[4096], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 4096;
      int v14 = v0 * v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v14 + v16;
      int v18 = v17 + v5;
      float v19 = arg1[v18];
      float v20 = v12 + v19;
      int v21 = 4096;
      int v22 = v0 * v21;
      int v23 = 128;
      int v24 = v4 * v23;
      int v25 = v22 + v24;
      int v26 = v25 + v5;
      arg2[v26] = v20;
    }
  }
}

void circt_loop_44(float arg0[4096], double arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      double v13 = static_cast<double>(v12);
      int v14 = 4096;
      int v15 = v0 * v14;
      int v16 = 128;
      int v17 = v4 * v16;
      int v18 = v15 + v17;
      int v19 = v18 + v5;
      arg1[v19] = v13;
    }
  }
}

void circt_loop_45(double arg0[4096], double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=12
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 + v17;
      int v19 = 32;
      int v20 = v0 * v19;
      int v21 = v20 + v4;
      int v22 = v21 + v0;
      arg1[v22] = v18;
    }
  }
}

void circt_loop_46(double arg0[32], double arg1, double arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    double v8 = arg0[v7];
    double v9 = v8 / arg1;
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg2[v13] = v9;
  }
}

void circt_loop_47(double arg0[4096], double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 - v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v4 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v5;
      arg0[v24] = v18;
    }
  }
}

void circt_loop_48(double arg0[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      double v13 = v12 * v12;
      int v14 = 4096;
      int v15 = v0 * v14;
      int v16 = 128;
      int v17 = v4 * v16;
      int v18 = v15 + v17;
      int v19 = v18 + v5;
      arg0[v19] = v13;
    }
  }
}

void circt_loop_49(double arg0[4096], double arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=12
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 + v17;
      int v19 = 32;
      int v20 = v0 * v19;
      int v21 = v20 + v4;
      int v22 = v21 + v0;
      arg1[v22] = v18;
    }
  }
}

void circt_loop_50(double arg0[32], double arg1, double arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    double v8 = arg0[v7];
    double v9 = v8 / arg1;
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg2[v13] = v9;
  }
}

void circt_loop_51(double arg0[32], float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    double v8 = arg0[v7];
    float v9 = static_cast<float>(v8);
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg1[v13] = v9;
  }
}

void circt_loop_52(float arg0[4096], float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=12
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      float v17 = arg1[v16];
      float v18 = v12 + v17;
      int v19 = 32;
      int v20 = v0 * v19;
      int v21 = v20 + v4;
      int v22 = v21 + v0;
      arg1[v22] = v18;
    }
  }
}

void circt_loop_53(float arg0[32], float arg1, float arg2[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    float v8 = arg0[v7];
    float v9 = v8 / arg1;
    int v10 = 32;
    int v11 = v0 * v10;
    int v12 = v11 + v3;
    int v13 = v12 + v0;
    arg2[v13] = v9;
  }
}

void circt_loop_54(float arg0[32], double arg1) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  for (int v3 = v0; v3 < v1; v3 += v2) {
    #pragma HLS pipeline II=1
    int v4 = 32;
    int v5 = v0 * v4;
    int v6 = v5 + v3;
    int v7 = v6 + v0;
    float v8 = arg0[v7];
    float v9 = static_cast<float>(arg1);
    float v10 = v8 + v9;
    int v11 = 32;
    int v12 = v0 * v11;
    int v13 = v12 + v3;
    int v14 = v13 + v0;
    arg0[v14] = v10;
  }
}

void circt_loop_55(float arg0[4096], float arg1[32], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      float v17 = arg1[v16];
      float v18 = v12 - v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v4 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v5;
      arg2[v24] = v18;
    }
  }
}

void circt_loop_56(float arg0[4096], float arg1[32]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v4;
      int v16 = v15 + v0;
      float v17 = arg1[v16];
      float v18 = v12 * v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v4 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v5;
      arg0[v24] = v18;
    }
  }
}

void circt_loop_57(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      float v13 = arg1[v5];
      float v14 = v12 * v13;
      int v15 = 4096;
      int v16 = v0 * v15;
      int v17 = 128;
      int v18 = v4 * v17;
      int v19 = v16 + v18;
      int v20 = v19 + v5;
      arg0[v20] = v14;
    }
  }
}

void circt_loop_58(float arg0[4096], float arg1[128]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      float v13 = arg1[v5];
      float v14 = v12 + v13;
      int v15 = 4096;
      int v16 = v0 * v15;
      int v17 = 128;
      int v18 = v4 * v17;
      int v19 = v16 + v18;
      int v20 = v19 + v5;
      arg0[v20] = v14;
    }
  }
}

void circt_loop_59(float arg0[65536], float arg1[65536]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  int v3 = 512;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v5 * v6;
      int v8 = v7 + v4;
      float v9 = arg0[v8];
      int v10 = 512;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      arg1[v12] = v9;
    }
  }
}

void circt_loop_60(float arg0, float arg1[16384]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 512;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 512;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      arg1[v8] = arg0;
    }
  }
}

void circt_loop_61(float arg0[512], float arg1[16384]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 512;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      float v6 = arg0[v5];
      int v7 = 512;
      int v8 = v4 * v7;
      int v9 = v8 + v5;
      arg1[v9] = v6;
    }
  }
}

void circt_loop_62(float arg0[16384], float arg1[16384]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 512;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 512;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      float v9 = arg0[v8];
      int v10 = 512;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      float v13 = arg1[v12];
      float v14 = v9 + v13;
      int v15 = 512;
      int v16 = v4 * v15;
      int v17 = v16 + v5;
      arg1[v17] = v14;
    }
  }
}

void circt_loop_63(float arg0[65536], float arg1[65536]) {
  int v0 = 0;
  int v1 = 512;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 512;
      int v7 = v5 * v6;
      int v8 = v7 + v4;
      float v9 = arg0[v8];
      int v10 = 128;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      arg1[v12] = v9;
    }
  }
}

void circt_loop_64(float arg0[128], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      float v6 = arg0[v5];
      int v7 = 128;
      int v8 = v4 * v7;
      int v9 = v8 + v5;
      arg1[v9] = v6;
    }
  }
}

void circt_loop_65(float arg0[4096], float arg1[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 128;
      int v7 = v4 * v6;
      int v8 = v7 + v5;
      float v9 = arg0[v8];
      int v10 = 128;
      int v11 = v4 * v10;
      int v12 = v11 + v5;
      float v13 = arg1[v12];
      float v14 = v9 + v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v16 + v5;
      arg1[v17] = v14;
    }
  }
}

void circt_loop_66(float arg0[4096], float arg1[4096], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v4 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v5;
      float v12 = arg0[v11];
      int v13 = 4096;
      int v14 = v0 * v13;
      int v15 = 128;
      int v16 = v4 * v15;
      int v17 = v14 + v16;
      int v18 = v17 + v5;
      float v19 = arg1[v18];
      float v20 = v12 + v19;
      int v21 = 4096;
      int v22 = v0 * v21;
      int v23 = 128;
      int v24 = v4 * v23;
      int v25 = v22 + v24;
      int v26 = v25 + v5;
      arg2[v26] = v20;
    }
  }
}


extern "C" void agent_region_000(float a0[4096], double a1, double a2, double a3[4096], double a4[32], double a5[32], float a6[32], float a7[32]) {
#pragma HLS INLINE off
  float local_a0[4096];
  for (int i=0; i<4096; ++i) local_a0[i] = a0[i];
  double local_a3[4096];
  double local_a4[32];
  double local_a5[32];
  float local_a6[32];
  float local_a7[32];
  double v12[4096];
  circt_loop_0(local_a0, v12);
  double v13[32];
  double v14[32];
  circt_loop_1(a1, v14);
  double v15[32];
  for (int i=0; i<32; ++i) v15[i] = v14[i];
  circt_loop_2(v12, v15);
  circt_loop_3(v15, a2, v13);
  circt_loop_4(v12, v13);
  circt_loop_5(v12);
  double v16[32];
  for (int i=0; i<32; ++i) v16[i] = v14[i];
  circt_loop_6(v12, v16);
  circt_loop_7(v16, a2, v13);
  float v17[32];
  circt_loop_8(v13, v17);
  for (int i=0; i<4096; ++i) local_a3[i] = v12[i];
  for (int i=0; i<32; ++i) local_a4[i] = v13[i];
  for (int i=0; i<32; ++i) local_a5[i] = v14[i];
  for (int i=0; i<32; ++i) local_a6[i] = v17[i];
  for (int i=0; i<32; ++i) local_a7[i] = v17[i];
  for (int i=0; i<4096; ++i) a3[i] = local_a3[i];
  for (int i=0; i<32; ++i) a4[i] = local_a4[i];
  for (int i=0; i<32; ++i) a5[i] = local_a5[i];
  for (int i=0; i<32; ++i) a6[i] = local_a6[i];
  for (int i=0; i<32; ++i) a7[i] = local_a7[i];
}
extern "C" void agent_region_001(float a0, float a1[32], float a2[32]) {
#pragma HLS INLINE off
  float local_a1[32];
  for (int i=0; i<32; ++i) local_a1[i] = a1[i];
  float local_a2[32];
  circt_loop_9(a0, local_a1);
  for (int i=0; i<32; ++i) local_a2[i] = local_a1[i];
  for (int i=0; i<32; ++i) a1[i] = local_a1[i];
  for (int i=0; i<32; ++i) a2[i] = local_a2[i];
}
extern "C" void agent_region_002(float a0[4096], float a1[32], float a2[32], float a3, float a4[32]) {
#pragma HLS INLINE off
  float local_a0[4096];
  for (int i=0; i<4096; ++i) local_a0[i] = a0[i];
  float local_a1[32];
  for (int i=0; i<32; ++i) local_a1[i] = a1[i];
  float local_a2[32];
  for (int i=0; i<32; ++i) local_a2[i] = a2[i];
  float local_a4[32];
  circt_loop_10(local_a0, local_a1);
  circt_loop_11(local_a1, a3, local_a2);
  for (int i=0; i<32; ++i) local_a4[i] = local_a2[i];
  for (int i=0; i<32; ++i) a1[i] = local_a1[i];
  for (int i=0; i<32; ++i) a2[i] = local_a2[i];
  for (int i=0; i<32; ++i) a4[i] = local_a4[i];
}
extern "C" void agent_region_003(float a0[32], float a1[32], double a2, float a3[32]) {
#pragma HLS INLINE off
  float local_a0[32];
  for (int i=0; i<32; ++i) local_a0[i] = a0[i];
  float local_a1[32];
  for (int i=0; i<32; ++i) local_a1[i] = a1[i];
  float local_a3[32];
  circt_loop_12(local_a0, a2, local_a1);
  for (int v7 = 0; v7 < 32; v7 += 1) {
  #pragma HLS PIPELINE II=1
    float v8 = local_a1[0*32 + v7*1 + 0*1];
    float v9 = 1.0 / std::sqrt(v8);
    local_a1[0*32 + v7*1 + 0*1] = v9;
  }
  for (int i=0; i<32; ++i) local_a3[i] = local_a1[i];
  for (int i=0; i<32; ++i) a1[i] = local_a1[i];
  for (int i=0; i<32; ++i) a3[i] = local_a3[i];
}
extern "C" void agent_region_004(float a0[4096], float a1[32], float a2[32], float a3[128], float a4[128], float a5[4096], float a6[4096]) {
#pragma HLS INLINE off
  float local_a0[4096];
  for (int i=0; i<4096; ++i) local_a0[i] = a0[i];
  float local_a1[32];
  for (int i=0; i<32; ++i) local_a1[i] = a1[i];
  float local_a2[32];
  for (int i=0; i<32; ++i) local_a2[i] = a2[i];
  float local_a3[128];
  for (int i=0; i<128; ++i) local_a3[i] = a3[i];
  float local_a4[128];
  for (int i=0; i<128; ++i) local_a4[i] = a4[i];
  float local_a5[4096];
  float local_a6[4096];
  float v11[4096];
  circt_loop_13(local_a0, local_a1, v11);
  circt_loop_14(v11, local_a2);
  circt_loop_15(v11, local_a3);
  circt_loop_16(v11, local_a4);
  for (int i=0; i<4096; ++i) local_a5[i] = v11[i];
  for (int i=0; i<4096; ++i) local_a6[i] = v11[i];
  for (int i=0; i<4096; ++i) a5[i] = local_a5[i];
  for (int i=0; i<4096; ++i) a6[i] = local_a6[i];
}
extern "C" void agent_region_005_region_006_region_007(float a0[4096], float a1[16384], float a2, float a3[128], float a4[16384], float a5[128], float a6[16384], float a7[128], double a8, long long a9, float a10, float a11[16384], float a12[128], float a13[4096], float a14[4096], double a15[4096], double a16[32], double a17[32], double a18, float a19[32], float a20[32], float a21, double a22, float a23[128], float a24[128], float a25[65536], float a26[512], float a27, float a28, float a29, float a30[65536], float a31[128], float a32[4096]) {
#pragma HLS INLINE off
  float local_a0[4096];
  for (int i=0; i<4096; ++i) local_a0[i] = a0[i];
  float local_a1[16384];
  for (int i=0; i<16384; ++i) local_a1[i] = a1[i];
  float local_a3[128];
  for (int i=0; i<128; ++i) local_a3[i] = a3[i];
  float local_a4[16384];
  for (int i=0; i<16384; ++i) local_a4[i] = a4[i];
  float local_a5[128];
  for (int i=0; i<128; ++i) local_a5[i] = a5[i];
  float local_a6[16384];
  for (int i=0; i<16384; ++i) local_a6[i] = a6[i];
  float local_a7[128];
  for (int i=0; i<128; ++i) local_a7[i] = a7[i];
  float local_a11[16384];
  for (int i=0; i<16384; ++i) local_a11[i] = a11[i];
  float local_a12[128];
  for (int i=0; i<128; ++i) local_a12[i] = a12[i];
  float local_a13[4096];
  for (int i=0; i<4096; ++i) local_a13[i] = a13[i];
  float local_a14[4096];
  for (int i=0; i<4096; ++i) local_a14[i] = a14[i];
  double local_a15[4096];
  for (int i=0; i<4096; ++i) local_a15[i] = a15[i];
  double local_a16[32];
  for (int i=0; i<32; ++i) local_a16[i] = a16[i];
  double local_a17[32];
  for (int i=0; i<32; ++i) local_a17[i] = a17[i];
  float local_a19[32];
  for (int i=0; i<32; ++i) local_a19[i] = a19[i];
  float local_a20[32];
  for (int i=0; i<32; ++i) local_a20[i] = a20[i];
  float local_a23[128];
  for (int i=0; i<128; ++i) local_a23[i] = a23[i];
  float local_a24[128];
  for (int i=0; i<128; ++i) local_a24[i] = a24[i];
  float local_a25[65536];
  for (int i=0; i<65536; ++i) local_a25[i] = a25[i];
  float local_a26[512];
  for (int i=0; i<512; ++i) local_a26[i] = a26[i];
  float local_a30[65536];
  for (int i=0; i<65536; ++i) local_a30[i] = a30[i];
  float local_a31[128];
  for (int i=0; i<128; ++i) local_a31[i] = a31[i];
  float local_a32[4096];
  float v43[16384];
  #pragma HLS ARRAY_PARTITION variable=v43 cyclic factor=8 dim=1
  circt_loop_17(local_a1, v43);
  float v44[4096];
  float v45[4096];
  #pragma HLS ARRAY_PARTITION variable=v45 cyclic factor=8 dim=1
  circt_loop_18(a2, v45);
  float v46[4096];
  #pragma HLS ARRAY_PARTITION variable=v46 cyclic factor=8 dim=1
  for (int i=0; i<4096; ++i) v46[i] = v45[i];
  for (int v47 = 0; v47 < 32; v47 += 16) {
    for (int v48 = 0; v48 < 128; v48 += 64) {
      for (int v52 = 0; v52 < 16; v52 += 1) {
        for (int v53 = 0; v53 < 128; v53 += 1) {
          for (int v54 = 0; v54 < 64; v54 += 1) {
          #pragma HLS LOOP_FLATTEN off
          #pragma HLS PIPELINE II=1
          #pragma HLS UNROLL factor=8
            float v55 = (local_a0 + v47*128 + 0*1)[v52*128 + v53*1];
            float v56 = (v43 + 0*128 + v48*1)[v53*128 + v54*1];
            float v57 = (v46 + v47*128 + v48*1)[v52*128 + v54*1];
            float v58 = v55 * v56;
            float v59;
            #pragma HLS BIND_OP variable=v59 op=fadd impl=fulldsp latency=8
            v59 = v57 + v58;
            (v46 + v47*128 + v48*1)[v52*128 + v54*1] = v59;
          }
        }
      }
    }
  }
  circt_loop_19(local_a3, v44);
  circt_loop_20(v46, v44);
  float v61[4096];
  float v62[4096];
  circt_loop_21(v44, v62);
  circt_loop_22(local_a4, v43);
  float v63[4096];
  #pragma HLS ARRAY_PARTITION variable=v63 cyclic factor=8 dim=1
  for (int i=0; i<4096; ++i) v63[i] = v45[i];
  for (int v64 = 0; v64 < 32; v64 += 16) {
    for (int v65 = 0; v65 < 128; v65 += 64) {
      for (int v69 = 0; v69 < 16; v69 += 1) {
        for (int v70 = 0; v70 < 128; v70 += 1) {
          for (int v71 = 0; v71 < 64; v71 += 1) {
          #pragma HLS LOOP_FLATTEN off
          #pragma HLS PIPELINE II=1
          #pragma HLS UNROLL factor=8
            float v72 = (local_a0 + v64*128 + 0*1)[v69*128 + v70*1];
            float v73 = (v43 + 0*128 + v65*1)[v70*128 + v71*1];
            float v74 = (v63 + v64*128 + v65*1)[v69*128 + v71*1];
            float v75 = v72 * v73;
            float v76;
            #pragma HLS BIND_OP variable=v76 op=fadd impl=fulldsp latency=8
            v76 = v74 + v75;
            (v63 + v64*128 + v65*1)[v69*128 + v71*1] = v76;
          }
        }
      }
    }
  }
  circt_loop_23(local_a5, v44);
  float v77[4096];
  circt_loop_24(v63, v44, v77);
  circt_loop_25(local_a6, v43);
  float v79[4096];
  #pragma HLS ARRAY_PARTITION variable=v79 cyclic factor=8 dim=1
  for (int i=0; i<4096; ++i) v79[i] = v45[i];
  for (int v80 = 0; v80 < 32; v80 += 16) {
    for (int v81 = 0; v81 < 128; v81 += 64) {
      for (int v85 = 0; v85 < 16; v85 += 1) {
        for (int v86 = 0; v86 < 128; v86 += 1) {
          for (int v87 = 0; v87 < 64; v87 += 1) {
          #pragma HLS LOOP_FLATTEN off
          #pragma HLS PIPELINE II=1
          #pragma HLS UNROLL factor=8
            float v88 = (local_a0 + v80*128 + 0*1)[v85*128 + v86*1];
            float v89 = (v43 + 0*128 + v81*1)[v86*128 + v87*1];
            float v90 = (v79 + v80*128 + v81*1)[v85*128 + v87*1];
            float v91 = v88 * v89;
            float v92;
            #pragma HLS BIND_OP variable=v92 op=fadd impl=fulldsp latency=8
            v92 = v90 + v91;
            (v79 + v80*128 + v81*1)[v85*128 + v87*1] = v92;
          }
        }
      }
    }
  }
  circt_loop_26(local_a7, v44);
  circt_loop_27(v79, v44);
  float v93[4096];
  circt_loop_28(v44, v93);
  circt_loop_29(v77, v61);
  float v96[4096];
  circt_loop_30(a2, v96);
  float v97[4096];
  for (int i=0; i<4096; ++i) v97[i] = v96[i];
  circt_loop_31(v62, v61, v97);
  circt_loop_32(v97, a8, v61);
  long long v99[128];
  for (int v100 = 0; v100 < 4; v100 += 1) {
    for (int v101 = 0; v101 < 32; v101 += 1) {
    #pragma HLS PIPELINE II=1
      v99[0*128 + v100*32 + v101*1] = a9;
    }
  }
  float v102[128];
  circt_loop_33(a10, v102);
  for (int v103 = 0; v103 < 4; v103 += 1) {
    for (int v104 = 0; v104 < 32; v104 += 1) {
      for (int v105 = 0; v105 < 32; v105 += 1) {
      #pragma HLS PIPELINE II=12
        float v106 = v61[0*4096 + v103*1024 + v104*32 + v105*1];
        float v107 = v102[0*128 + v103*32 + v104*1];
        long long v108 = v99[0*128 + v103*32 + v104*1];
        long long v109 = v105;
        float v110 = std::fmax(v106, v107);
        bool v111 = v106 > v107;
        long long v112 = v111 ? v109 : v108;
        v102[0*128 + v103*32 + v104*1] = v110;
        v99[0*128 + v103*32 + v104*1] = v112;
      }
    }
  }
  circt_loop_34(v61, v102);
  for (int v114 = 0; v114 < 4; v114 += 1) {
    for (int v115 = 0; v115 < 32; v115 += 1) {
      for (int v116 = 0; v116 < 32; v116 += 1) {
      #pragma HLS PIPELINE II=1
        float v117 = v61[0*4096 + v114*1024 + v115*32 + v116*1];
        float v118 = std::exp(v117);
        v61[0*4096 + v114*1024 + v115*32 + v116*1] = v118;
      }
    }
  }
  float v119[128];
  circt_loop_35(a2, v119);
  circt_loop_36(v61, v119);
  circt_loop_37(v61, v119);
  circt_loop_38(v61, v93, v96);
  float v122[4096];
  circt_loop_39(v96, v122);
  circt_loop_40(local_a11, v43);
  float v124[4096];
  #pragma HLS ARRAY_PARTITION variable=v124 cyclic factor=8 dim=1
  for (int i=0; i<4096; ++i) v124[i] = v45[i];
  for (int v125 = 0; v125 < 32; v125 += 16) {
    for (int v126 = 0; v126 < 128; v126 += 64) {
      for (int v130 = 0; v130 < 16; v130 += 1) {
        for (int v131 = 0; v131 < 128; v131 += 1) {
          for (int v132 = 0; v132 < 64; v132 += 1) {
          #pragma HLS LOOP_FLATTEN off
          #pragma HLS PIPELINE II=1
          #pragma HLS UNROLL factor=8
            float v133 = (v122 + v125*128 + 0*1)[v130*128 + v131*1];
            float v134 = (v43 + 0*128 + v126*1)[v131*128 + v132*1];
            float v135 = (v124 + v125*128 + v126*1)[v130*128 + v132*1];
            float v136 = v133 * v134;
            float v137;
            #pragma HLS BIND_OP variable=v137 op=fadd impl=fulldsp latency=8
            v137 = v135 + v136;
            (v124 + v125*128 + v126*1)[v130*128 + v132*1] = v137;
          }
        }
      }
    }
  }
  circt_loop_41(local_a12, v44);
  circt_loop_42(v124, v44);
  float v139[4096];
  circt_loop_43(local_a13, v44, v139);
  circt_loop_44(v139, local_a15);
  double v140[32];
  for (int i=0; i<32; ++i) v140[i] = local_a16[i];
  circt_loop_45(local_a15, v140);
  circt_loop_46(v140, a18, local_a17);
  circt_loop_47(local_a15, local_a17);
  circt_loop_48(local_a15);
  circt_loop_49(local_a15, local_a16);
  circt_loop_50(local_a16, a18, local_a17);
  circt_loop_51(local_a17, local_a19);
  circt_loop_52(v139, local_a20);
  float v141[32];
  circt_loop_53(local_a20, a21, v141);
  circt_loop_54(local_a19, a22);
  for (int v142 = 0; v142 < 32; v142 += 1) {
  #pragma HLS PIPELINE II=1
    float v143 = local_a19[0*32 + v142*1 + 0*1];
    float v144 = 1.0 / std::sqrt(v143);
    local_a19[0*32 + v142*1 + 0*1] = v144;
  }
  circt_loop_55(v139, v141, local_a14);
  circt_loop_56(local_a14, local_a19);
  circt_loop_57(local_a14, local_a23);
  circt_loop_58(local_a14, local_a24);
  float v146[65536];
  #pragma HLS ARRAY_PARTITION variable=v146 cyclic factor=8 dim=1
  circt_loop_59(local_a25, v146);
  float v147[16384];
  float v148[16384];
  #pragma HLS ARRAY_PARTITION variable=v148 cyclic factor=8 dim=1
  circt_loop_60(a2, v148);
  for (int v149 = 0; v149 < 32; v149 += 16) {
    for (int v150 = 0; v150 < 512; v150 += 256) {
      for (int v154 = 0; v154 < 16; v154 += 1) {
        for (int v155 = 0; v155 < 128; v155 += 1) {
          for (int v156 = 0; v156 < 256; v156 += 1) {
          #pragma HLS LOOP_FLATTEN off
          #pragma HLS PIPELINE II=1
          #pragma HLS UNROLL factor=8
            float v157 = (local_a14 + v149*128 + 0*1)[v154*128 + v155*1];
            float v158 = (v146 + 0*512 + v150*1)[v155*512 + v156*1];
            float v159 = (v148 + v149*512 + v150*1)[v154*512 + v156*1];
            float v160 = v157 * v158;
            float v161;
            #pragma HLS BIND_OP variable=v161 op=fadd impl=fulldsp latency=8
            v161 = v159 + v160;
            (v148 + v149*512 + v150*1)[v154*512 + v156*1] = v161;
          }
        }
      }
    }
  }
  circt_loop_61(local_a26, v147);
  circt_loop_62(v148, v147);
  float v163[16384];
  for (int v164 = 0; v164 < 32; v164 += 1) {
    for (int v165 = 0; v165 < 512; v165 += 1) {
    #pragma HLS PIPELINE II=1
      float v166 = v147[0*16384 + v164*512 + v165*1];
      float v167 = v166 / a27;
      float v168 = std::erf(v167);
      float v169 = v168 + a28;
      float v170 = v169 * a29;
      float v171 = v166 * v170;
      v163[0*16384 + v164*512 + v165*1] = v171;
    }
  }
  float v173[65536];
  #pragma HLS ARRAY_PARTITION variable=v173 cyclic factor=8 dim=1
  circt_loop_63(local_a30, v173);
  for (int v174 = 0; v174 < 32; v174 += 16) {
    for (int v175 = 0; v175 < 128; v175 += 64) {
      for (int v179 = 0; v179 < 16; v179 += 1) {
        for (int v180 = 0; v180 < 512; v180 += 1) {
          for (int v181 = 0; v181 < 64; v181 += 1) {
          #pragma HLS LOOP_FLATTEN off
          #pragma HLS PIPELINE II=1
          #pragma HLS UNROLL factor=8
            float v182 = (v163 + v174*512 + 0*1)[v179*512 + v180*1];
            float v183 = (v173 + 0*128 + v175*1)[v180*128 + v181*1];
            float v184 = (v45 + v174*128 + v175*1)[v179*128 + v181*1];
            float v185 = v182 * v183;
            float v186;
            #pragma HLS BIND_OP variable=v186 op=fadd impl=fulldsp latency=8
            v186 = v184 + v185;
            (v45 + v174*128 + v175*1)[v179*128 + v181*1] = v186;
          }
        }
      }
    }
  }
  circt_loop_64(local_a31, v44);
  circt_loop_65(v45, v44);
  circt_loop_66(v139, v44, local_a14);
  for (int i=0; i<4096; ++i) local_a32[i] = local_a14[i];
  for (int i=0; i<4096; ++i) a14[i] = local_a14[i];
  for (int i=0; i<4096; ++i) a15[i] = local_a15[i];
  for (int i=0; i<32; ++i) a16[i] = local_a16[i];
  for (int i=0; i<32; ++i) a17[i] = local_a17[i];
  for (int i=0; i<32; ++i) a19[i] = local_a19[i];
  for (int i=0; i<32; ++i) a20[i] = local_a20[i];
  for (int i=0; i<4096; ++i) a32[i] = local_a32[i];
}
extern "C" void encoder(float a0[4096], float out[4096], float *weights, float *work32, double *work64) {
#pragma HLS INTERFACE m_axi port=a0 bundle=g_a0 offset=slave
#pragma HLS INTERFACE m_axi port=out bundle=g_out offset=slave
#pragma HLS INTERFACE m_axi port=weights bundle=g_weights offset=slave
#pragma HLS INTERFACE m_axi port=work32 bundle=g_work32 offset=slave
#pragma HLS INTERFACE m_axi port=work64 bundle=g_work64 offset=slave
  double v29[32];
  #pragma HLS BIND_STORAGE variable=v29 type=ram_2p impl=bram
  double v30[32];
  #pragma HLS BIND_STORAGE variable=v30 type=ram_2p impl=bram
  float v31[32];
  #pragma HLS BIND_STORAGE variable=v31 type=ram_2p impl=bram
  float v32[32];
  #pragma HLS BIND_STORAGE variable=v32 type=ram_2p impl=bram
  agent_region_000(a0, 0.0, 128.0, (work64 + 0), v29, v30, v31, v32);
  float v34[32];
  #pragma HLS BIND_STORAGE variable=v34 type=ram_2p impl=bram
  agent_region_001(0.0, (work32 + 0), v34);
  for (int i=0; i<32; ++i) (work32 + 32)[i] = v34[i];
  float v37[32];
  #pragma HLS BIND_STORAGE variable=v37 type=ram_2p impl=bram
  agent_region_002(a0, (work32 + 32), (work32 + 64), 128.0, v37);
  float v38[32];
  #pragma HLS BIND_STORAGE variable=v38 type=ram_2p impl=bram
  agent_region_003(v32, v31, 1e-05, v38);
  agent_region_004(a0, v37, v38, (weights + 0), (weights + 128), (work32 + 96), (work32 + 4192));
  agent_region_005_region_006_region_007((work32 + 4192), (weights + 256), 0.0, (weights + 16640), (weights + 16768), (weights + 33152), (weights + 33280), (weights + 49664), 5.656854249492381, 0, (-INFINITY), (weights + 49792), (weights + 66176), a0, (work32 + 96), (work64 + 0), v30, v29, 128.0, v31, v34, 128.0, 1e-05, (weights + 66304), (weights + 66432), (weights + 66560), (weights + 132096), 1.4142135381698608, 1.0, 0.5, (weights + 132608), (weights + 198144), (work32 + 8288));
  for (int i=0; i<4096; ++i) out[i] = (work32 + 8288)[i];
}
