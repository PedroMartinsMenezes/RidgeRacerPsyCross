/* 0x8003DFE0: Records: the default lap / race times (0x80075440 / 0x80075450 into D_801D7628 / D_8012CD38, the second pair 0xC6 less) and the default 6-entry ranking 0x80075460 into D_8007C488 (from game_init) */
/* From rr-decomp src/fn/func_8003DFE0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b, c; } E3;
extern s32 D_80075440[], D_80075450[]; extern s32 D_801D7628[][4], D_8012CD38[][4], D_801D7648[][4], D_8012CD58[][4];
extern E3 D_8007C488[], D_80075460[];
void records_init_defaults(void) {
    s32 i, j;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            D_801D7628[j][i] = D_80075440[i];
            D_8012CD38[j][i] = D_80075450[i];
        }
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            D_801D7648[j][i] = D_80075440[i] - 0xC6;
            D_8012CD58[j][i] = D_80075450[i] - 0xC6;
        }
    }
    for (i = 0; i < 6; i++) D_8007C488[i] = D_80075460[i];
}
