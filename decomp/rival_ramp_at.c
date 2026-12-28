/* 0x80024728: Rivals: ramp id when the car is fast (+0x88 >= 0x540) on a jump ramp (as track_ramp_at) */
/* From rr-decomp src/fn/func_80024728.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[8]; s32 w8; u8 _c[0x88 - 0xC]; s32 w88; } Car;
extern s32 D_801E90E0; extern s16 D_801D77B8, D_8007C210;
s32 rival_ramp_at(Car *p) {
    s32 x;
    if (p->w88 >= 0x540) {
        x = ((p->w8 + (D_801E90E0 << 16)) % (D_801E90E0 << 8)) & ~0xFF;
        if (D_801D77B8) {
            if (D_8007C210 < 3) {
                if (x == 0x3400) return 5;
                if (x == 0x7900) return 6;
            } else {
                if (x == 0x3400) return 5;
                if (x == 0xE900) return 6;
            }
        } else if (D_8007C210 < 3) {
            if (x == 0x7900) return 1;
        } else {
            if (x == 0xE900) return 2;
            if (x == 0x7700) return 3;
            if (x == 0x5D00) return 4;
        }
    }
    return 0;
}
