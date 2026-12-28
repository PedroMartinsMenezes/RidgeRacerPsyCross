/* 0x80031FD0: Menu: auto-repeat count for up / down held (D_8012D080) */
/* From rr-decomp src/fn/func_80031FD0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_801D35A8[]; extern s32 D_8012D080;
void menu_key_repeat(void) {
    if (D_801D35A8[1] & 0x1000) {
        if (D_8012D080 > 0) D_8012D080 = 0;
        D_8012D080--;
    } else if (D_801D35A8[1] & 0x4000) {
        if (D_8012D080 < 0) D_8012D080 = 0;
        D_8012D080++;
    } else {
        D_8012D080 = 0;
    }
    if (D_8012D080 < -25) {
        if (((D_8012D080 + 26) & 3) == 0) D_801D35A8[3] |= 0x1000;
    } else if (D_8012D080 >= 26 && ((D_8012D080 - 26) & 3) == 0) {
        D_801D35A8[3] |= 0x4000;
    }
}
