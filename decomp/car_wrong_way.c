/* 0x8001B2D4: Car: 1 when the heading +0xA8 points back against the track heading at the car (flipped on the reverse course D_801733B8) */
/* From rr-decomp src/fn/func_8001B2D4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0xA]; s16 hA; u8 _c[8]; } Seg;
typedef struct { u8 _0[8]; s32 w8; u8 _c[0xA8 - 0xC]; s32 wA8; } Car;
extern s32 D_801E90E0; extern Seg *D_801733D8; extern s16 D_801733B8;
s32 car_wrong_way(Car *p) {
    s32 m = D_801E90E0;
    s32 i = ((p->w8 >> 8) + (m << 8)) % m;
    s32 a = 0x800 - D_801733D8[i].hA;
    s32 r = (u32)(((p->wA8 - a) & 0xFFF) - 0x401) < 0x7FF;
    return D_801733B8 ? !r : r;
}
