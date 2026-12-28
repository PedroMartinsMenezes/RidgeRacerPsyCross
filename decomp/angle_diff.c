/* 0x80019CA8: Math: signed difference b - a of two 0x1000-per-turn angles, -0x800..0x800 */
#include "rr.h"

int angle_diff(int arg0, int arg1) {
    int temp_a0;
    int temp_v0;
    int var_a0;
    int var_v0;
    int var_v1;

    temp_a0 = arg0 & 0xFFF;
    temp_v0 = arg1 & 0xFFF;
    var_v1 = temp_a0 < temp_v0;
    if (var_v1 != 0) {
        var_a0 = temp_v0 - temp_a0;
    } else {
        var_a0 = temp_a0 - temp_v0;
    }
    if (var_a0 >= 0x801) {
        var_a0 = 0x1000 - var_a0;
        var_v1 = var_v1 == 0;
    }
    var_v0 = var_a0;
    if (var_v1 == 0) {
        var_v0 = -var_v0;
    }
    return var_v0;
}
