/* 0x80039EB0: CD-DA music: the TOC table at D_801D3500 (tracks 2..D_801D9048), min / sec / sector binary -> BCD */
/* From rr-decomp src/fn/func_80039EB0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u8 D_801D3500[][4]; extern s16 D_801D9048;
void toc_to_bcd(void) {
    s32 i, t;
    for (i = 2; i <= D_801D9048; i++) {
        t = D_801D3500[i][2]; D_801D3500[i][2] = (t / 10) * 16 + t % 10;
        t = D_801D3500[i][1]; D_801D3500[i][1] = (t / 10) * 16 + t % 10;
        t = D_801D3500[i][0]; D_801D3500[i][0] = (t / 10) * 16 + t % 10;
    }
}
