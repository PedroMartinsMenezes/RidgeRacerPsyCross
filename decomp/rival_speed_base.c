/* 0x80022B4C: Rivals: base target speed for the car's state */
/* From rr-decomp src/fn/func_80022B4C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0x96]; s16 h96; u8 _98[0xA2 - 0x98]; s16 hA2; u8 _a4[0xAE - 0xA4]; s16 hAE; u8 _b0[0xF8 - 0xB0]; s32 wF8; u8 _fc[4]; s32 w100; u8 _104[8]; u32 w10C; s32 w110; } Car;
void rival_speed_base(Car *p, s32 *a, s32 *b) {
    if (p->hAE) {
        if (p->hA2 == -2) {
            *a = 0;
            *b = p->w100;
        } else if (p->h96 == -1) {
            *a = p->w10C * 6 / 5;
        } else {
            *a = p->w10C * 14 / 11;
        }
    } else if (p->hA2 == 0) {
        *a = p->wF8;
    } else if (p->hA2 == 1) {
        *a = p->w10C;
    } else if (p->hA2 == 2) {
        *a = p->w110;
    }
}
