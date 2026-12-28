/* 0x80038264: Math: absolute difference of two 0x1000-per-turn angles (same code as angle_absdiff) */
#include "rr.h"

int angle_absdiff2(int arg0, int arg1) {
    int temp_a0;
    int temp_v1;
    int var_a0;

    temp_v1 = arg0 & 0xFFF;
    temp_a0 = arg1 & 0xFFF;
    if (temp_v1 < temp_a0) {
        var_a0 = temp_a0 - temp_v1;
    } else {
        var_a0 = temp_v1 - temp_a0;
    }
    if (var_a0 >= 0x801) {
        var_a0 = 0x1000 - var_a0;
    }
    return var_a0;
}
