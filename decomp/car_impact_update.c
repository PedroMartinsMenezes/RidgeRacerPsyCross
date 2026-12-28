/* 0x800330C4: Car: the impact (car_impact_start) dying down over its 30 frames, on the pitch +0x20 (kinds 1, 3, 5) or the roll +0x28 (2, 4) */
/* From rr-decomp src/fn/func_800330C4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
/* jtbl: jtbl_80010734 */
typedef struct { u8 _0[0x20]; s32 w20; u8 _24[4]; s32 w28; } Car;
extern s32 D_8012D900, D_801E91D0, D_8012CF88, D_8012D8F8;
s32 rsin(s32);
void car_impact_update(Car *p) {
    s32 a, v;
    if (!D_8012D900) return;
    if (--D_801E91D0 == 0) {
        D_8012D900 = 0;
        D_8012CF88 = 0;
    }
    a = D_801E91D0 * D_8012D8F8 / 128;
    v = rsin((D_801E91D0 * 3 << 12) / 30) * a / 2048;
    switch (D_8012D900) {
    case 1:
    case 3:
    case 5:
        D_8012CF88 = v + a;
        p->w20 += D_8012CF88;
        break;
    case 2:
    case 4:
        p->w28 += v;
        break;
    }
}
