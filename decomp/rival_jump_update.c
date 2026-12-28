/* 0x8002483C: Rivals: off a ramp (rival_ramp_at) the car is airborne (+0xA8) and its pitch follows the jump */
/* From rr-decomp src/fn/func_8002483C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0x20]; s32 w20; u8 _24[0x88 - 0x24]; s32 w88; u8 _8c[0xA8 - 0x8C]; s16 hA8; u8 _aa[0xE4 - 0xAA]; s16 hE4; s16 hE6; u8 _e8[4]; s32 wEC; s32 wF0; } Car;
extern s32 D_80073E5C[];
s32 rival_ramp_at(Car *);
void rival_jump_update(Car *p) {
    s32 k, v, t;
    if (p->hA8 == 1) {
        p->w20 = p->wF0 + p->wEC;
    } else if (p->hA8 == 0 && p->hE6 == 0 && (k = rival_ramp_at(p))) {
        p->hA8 = 1;
        v = p->w88;
        if (v > 0x578) v = 0x578;
        t = -(v / D_80073E5C[k]) * 2 / 3;
        p->hE4 = 0;
        p->wEC = t;
        p->wF0 = p->w20 - t;
    }
}
