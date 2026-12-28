/* 0x80033218: Track: ramp id 1..6 when the car is fast (+0xA0 >= 0x4C0) on a jump ramp (fixed track positions per course and direction), else 0 */
/* From rr-decomp src/fn/func_80033218.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[8]; s32 w8; u8 _c[0xA0 - 0xC]; s32 wA0; } Car;
extern s32 D_801E90E0; extern s16 D_801733B8, D_8007C210; extern s32 D_8012D900;
s32 car_wrong_way(Car *);
s32 track_ramp_at(Car *p) {
    s32 x;
    if (p->wA0 >= 0x4C0 && !D_8012D900) {
        x = ((p->w8 + (D_801E90E0 << 16)) % (D_801E90E0 << 8)) & ~0xFF;
        if (D_801733B8 != car_wrong_way(p)) {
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
