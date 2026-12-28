/* 0x8003776C: Scenery texture banks: the RAM copies hold banks 0 and 1 for all 256 rows (D_801D7C10 = 0, D_801D7D10 = 1), D_801D9058 = -1 */
/* From rr-decomp src/fn/func_8003776C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u8 D_801D7C10[2][256];
extern s32 D_801D9058;
void tex_bank_state_init(void) {
    s32 i, j;
    for (i = 0; i < 2; i++) for (j = 255; j >= 0; j--) D_801D7C10[i][j] = i;
    D_801D9058 = -1;
}
