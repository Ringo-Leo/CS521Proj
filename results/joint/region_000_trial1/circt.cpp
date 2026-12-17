// CIRCT Ringo-Leo/circt 43a6e66 (Vitis HLS emitter)
#include <ap_int.h>

void circt_loop_0(float arg0[4096], double arg1[4096]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v5 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v4;
      float v12 = arg0[v11];
      double v13 = static_cast<double>(v12);
      int v14 = 4096;
      int v15 = v0 * v14;
      int v16 = 128;
      int v17 = v5 * v16;
      int v18 = v15 + v17;
      int v19 = v18 + v4;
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
  int v1 = 128;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v5 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v4;
      double v12 = arg0[v11];
      int v13 = 32;
      int v14 = v0 * v13;
      int v15 = v14 + v5;
      int v16 = v15 + v0;
      double v17 = arg1[v16];
      double v18 = v12 - v17;
      int v19 = 4096;
      int v20 = v0 * v19;
      int v21 = 128;
      int v22 = v5 * v21;
      int v23 = v20 + v22;
      int v24 = v23 + v4;
      arg0[v24] = v18;
    }
  }
}

void circt_loop_5(double arg0[4096]) {
  int v0 = 0;
  int v1 = 128;
  int v2 = 1;
  int v3 = 32;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      #pragma HLS pipeline II=1
      int v6 = 4096;
      int v7 = v0 * v6;
      int v8 = 128;
      int v9 = v5 * v8;
      int v10 = v7 + v9;
      int v11 = v10 + v4;
      double v12 = arg0[v11];
      double v13 = v12 * v12;
      int v14 = 4096;
      int v15 = v0 * v14;
      int v16 = 128;
      int v17 = v5 * v16;
      int v18 = v15 + v17;
      int v19 = v18 + v4;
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

void circt_loop_19(float arg0[4096], float arg1[16384], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=12
        int v7 = 128;
        int v8 = v4 * v7;
        int v9 = v8 + v6;
        float v10 = arg0[v9];
        int v11 = 128;
        int v12 = v6 * v11;
        int v13 = v12 + v5;
        float v14 = arg1[v13];
        int v15 = 128;
        int v16 = v4 * v15;
        int v17 = v16 + v5;
        float v18 = arg2[v17];
        float v19 = v10 * v14;
        float v20 = v18 + v19;
        int v21 = 128;
        int v22 = v4 * v21;
        int v23 = v22 + v5;
        arg2[v23] = v20;
      }
    }
  }
}

void circt_loop_20(float arg0[128], float arg1[4096]) {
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

void circt_loop_21(float arg0[4096], float arg1[4096]) {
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

void circt_loop_22(float arg0[4096], float arg1[4096]) {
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

void circt_loop_23(float arg0[16384], float arg1[16384]) {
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

void circt_loop_24(float arg0[4096], float arg1[16384], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=12
        int v7 = 128;
        int v8 = v4 * v7;
        int v9 = v8 + v6;
        float v10 = arg0[v9];
        int v11 = 128;
        int v12 = v6 * v11;
        int v13 = v12 + v5;
        float v14 = arg1[v13];
        int v15 = 128;
        int v16 = v4 * v15;
        int v17 = v16 + v5;
        float v18 = arg2[v17];
        float v19 = v10 * v14;
        float v20 = v18 + v19;
        int v21 = 128;
        int v22 = v4 * v21;
        int v23 = v22 + v5;
        arg2[v23] = v20;
      }
    }
  }
}

void circt_loop_25(float arg0[128], float arg1[4096]) {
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

void circt_loop_26(float arg0[4096], float arg1[4096], float arg2[4096]) {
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

void circt_loop_27(float arg0[16384], float arg1[16384]) {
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

void circt_loop_28(float arg0[4096], float arg1[16384], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=12
        int v7 = 128;
        int v8 = v4 * v7;
        int v9 = v8 + v6;
        float v10 = arg0[v9];
        int v11 = 128;
        int v12 = v6 * v11;
        int v13 = v12 + v5;
        float v14 = arg1[v13];
        int v15 = 128;
        int v16 = v4 * v15;
        int v17 = v16 + v5;
        float v18 = arg2[v17];
        float v19 = v10 * v14;
        float v20 = v18 + v19;
        int v21 = 128;
        int v22 = v4 * v21;
        int v23 = v22 + v5;
        arg2[v23] = v20;
      }
    }
  }
}

void circt_loop_29(float arg0[128], float arg1[4096]) {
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

void circt_loop_30(float arg0[4096], float arg1[4096]) {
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

void circt_loop_31(float arg0[4096], float arg1[4096]) {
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

void circt_loop_32(float arg0[4096], float arg1[4096]) {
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

void circt_loop_33(float arg0, float arg1[4096]) {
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

void circt_loop_34(float arg0[4096], float arg1[4096], float arg2[4096]) {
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

void circt_loop_35(float arg0[4096], double arg1, float arg2[4096]) {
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

void circt_loop_36(float arg0, float arg1[128]) {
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

void circt_loop_38(float arg0, float arg1[128]) {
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

void circt_loop_39(float arg0[4096], float arg1[128]) {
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

void circt_loop_40(float arg0[4096], float arg1[128]) {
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

void circt_loop_41(float arg0[4096], float arg1[4096], float arg2[4096]) {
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

void circt_loop_42(float arg0[4096], float arg1[4096]) {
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

void circt_loop_43(float arg0[16384], float arg1[16384]) {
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

void circt_loop_44(float arg0[4096], float arg1[16384], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  for (int v4 = v0; v4 < v1; v4 += v2) {
    for (int v5 = v0; v5 < v3; v5 += v2) {
      for (int v6 = v0; v6 < v3; v6 += v2) {
        #pragma HLS pipeline II=12
        int v7 = 128;
        int v8 = v4 * v7;
        int v9 = v8 + v6;
        float v10 = arg0[v9];
        int v11 = 128;
        int v12 = v6 * v11;
        int v13 = v12 + v5;
        float v14 = arg1[v13];
        int v15 = 128;
        int v16 = v4 * v15;
        int v17 = v16 + v5;
        float v18 = arg2[v17];
        float v19 = v10 * v14;
        float v20 = v18 + v19;
        int v21 = 128;
        int v22 = v4 * v21;
        int v23 = v22 + v5;
        arg2[v23] = v20;
      }
    }
  }
}

void circt_loop_45(float arg0[128], float arg1[4096]) {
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

void circt_loop_46(float arg0[4096], float arg1[4096]) {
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

void circt_loop_47(float arg0[4096], float arg1[4096], float arg2[4096]) {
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

void circt_loop_48(float arg0[4096], double arg1[4096]) {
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

void circt_loop_51(double arg0[4096], double arg1[32]) {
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

void circt_loop_52(double arg0[4096]) {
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

void circt_loop_53(double arg0[4096], double arg1[32]) {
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

void circt_loop_54(double arg0[32], double arg1, double arg2[32]) {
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

void circt_loop_55(double arg0[32], float arg1[32]) {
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

void circt_loop_56(float arg0[4096], float arg1[32]) {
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

void circt_loop_57(float arg0[32], float arg1, float arg2[32]) {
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

void circt_loop_58(float arg0[32], double arg1) {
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

void circt_loop_59(float arg0[4096], float arg1[32], float arg2[4096]) {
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

void circt_loop_60(float arg0[4096], float arg1[32]) {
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

void circt_loop_61(float arg0[4096], float arg1[128]) {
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

void circt_loop_62(float arg0[4096], float arg1[128]) {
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

void circt_loop_63(float arg0[65536], float arg1[65536]) {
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

void circt_loop_64(float arg0, float arg1[16384]) {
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

void circt_loop_65(float arg0[4096], float arg1[65536], float arg2[16384]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 512;
  int v4 = 128;
  for (int v5 = v0; v5 < v1; v5 += v2) {
    for (int v6 = v0; v6 < v3; v6 += v2) {
      for (int v7 = v0; v7 < v4; v7 += v2) {
        #pragma HLS pipeline II=12
        int v8 = 128;
        int v9 = v5 * v8;
        int v10 = v9 + v7;
        float v11 = arg0[v10];
        int v12 = 512;
        int v13 = v7 * v12;
        int v14 = v13 + v6;
        float v15 = arg1[v14];
        int v16 = 512;
        int v17 = v5 * v16;
        int v18 = v17 + v6;
        float v19 = arg2[v18];
        float v20 = v11 * v15;
        float v21 = v19 + v20;
        int v22 = 512;
        int v23 = v5 * v22;
        int v24 = v23 + v6;
        arg2[v24] = v21;
      }
    }
  }
}

void circt_loop_66(float arg0[512], float arg1[16384]) {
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

void circt_loop_67(float arg0[16384], float arg1[16384]) {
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

void circt_loop_68(float arg0[65536], float arg1[65536]) {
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

void circt_loop_69(float arg0[16384], float arg1[65536], float arg2[4096]) {
  int v0 = 0;
  int v1 = 32;
  int v2 = 1;
  int v3 = 128;
  int v4 = 512;
  for (int v5 = v0; v5 < v1; v5 += v2) {
    for (int v6 = v0; v6 < v3; v6 += v2) {
      for (int v7 = v0; v7 < v4; v7 += v2) {
        #pragma HLS pipeline II=12
        int v8 = 512;
        int v9 = v5 * v8;
        int v10 = v9 + v7;
        float v11 = arg0[v10];
        int v12 = 128;
        int v13 = v7 * v12;
        int v14 = v13 + v6;
        float v15 = arg1[v14];
        int v16 = 128;
        int v17 = v5 * v16;
        int v18 = v17 + v6;
        float v19 = arg2[v18];
        float v20 = v11 * v15;
        float v21 = v19 + v20;
        int v22 = 128;
        int v23 = v5 * v22;
        int v24 = v23 + v6;
        arg2[v24] = v21;
      }
    }
  }
}

void circt_loop_70(float arg0[128], float arg1[4096]) {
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

void circt_loop_71(float arg0[4096], float arg1[4096]) {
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

void circt_loop_72(float arg0[4096], float arg1[4096], float arg2[4096]) {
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

