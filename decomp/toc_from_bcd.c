/* 0x80039DF4: CD-DA music: the TOC table at D_801D3500 (tracks 2..D_801D9048), min / sec / sector BCD -> binary */
/* From rr-decomp src/fn/func_80039DF4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u8 D_801D3500[][4]; extern s16 D_801D9048;
void toc_from_bcd(void) {
    s32 i, t;
    for (i = 2; i <= D_801D9048; i++) {
        t = D_801D3500[i][2]; D_801D3500[i][2] = (t >> 4) * 10 + (t & 0xF);
        t = D_801D3500[i][1]; D_801D3500[i][1] = (t >> 4) * 10 + (t & 0xF);
        t = D_801D3500[i][0]; D_801D3500[i][0] = (t >> 4) * 10 + (t & 0xF);
    }
}
