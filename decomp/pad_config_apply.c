/* 0x8002E6A8: Input: the button configuration (two tables 0x80074298 / 0x800742D8 by index) into the button masks at 0x801D7778.. (steering, gears, throttle, brake) */
/* From rr-decomp src/fn/func_8002E6A8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_80074298[][8];
extern u16 D_800742D8[][8];
extern u16 D_801D7778[2][8];
void pad_config_apply(s32 a, s32 b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        D_801D7778[0][i] = D_80074298[a][i];
        D_801D7778[1][i] = D_800742D8[b][i];
    }
}
