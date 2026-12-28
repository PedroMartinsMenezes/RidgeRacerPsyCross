/* 0x80023FF8: Rivals: body roll +0x7C from the heading change, eased by 2 toward +-30 */
/* From rr-decomp src/fn/func_80023FF8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0x28]; s32 w28; u8 _2c[0x7C - 0x2C]; s32 w7C; u8 _80[0xC8 - 0x80]; s32 wC8; s32 wCC; } Car;
void rival_roll_update(Car *p) {
    s32 d = p->wC8 - p->wCC;
    s32 v;
    if ((u32)(d + 80) < 161) {
        if (p->w28 != 0) {
            if (p->w28 > 0) p->w7C = p->w28 - 2;
            else p->w7C = p->w28 + 2;
        }
    } else if (d > 80) {
        v = p->w28;
        if (v < 30) p->w7C = v + 2;
        else p->w7C = v;
    } else {
        v = p->w28;
        if (v >= -14) p->w7C = v - 2;
        else p->w7C = v;
    }
}
