/* 0x800379C0: Scenery texture banks: end of frame (main loop @8001249C) swaps up to D_801D9020 VRAM rows (from D_801E90B8, bank D_801D9058, -1 = none pending) with tex_swap_row while VSync(1) < 0x1D6; rows left wait for the next frame */
/* From rr-decomp src/fn/func_800379C0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_801D9058, D_801D9020, D_801E90B8, D_801E91E8;
s32 VSync(s32); void tex_swap_row(s32);
void tex_swap_step(void) {
    s32 i;
    if (D_801D9058 < 0) return;
    if (D_801D9058 == 0) {
        for (i = 0; i < D_801D9020; i++) {
            if (VSync(1) >= 0x1D6) break;
            tex_swap_row((D_801D9058 << 8) + D_801E90B8 + i);
        }
        D_801E91E8 -= D_801D9020 - i;
    } else {
        for (i = 0; i < D_801D9020;) {
            if (VSync(1) >= 0x1D6) break;
            i++;
            tex_swap_row((D_801D9058 << 8) + D_801E90B8 + D_801D9020 - i);
        }
        D_801E91E8 += D_801D9020 - i;
    }
    if (D_801D9020 == i) D_801D9058 = -1;
}
