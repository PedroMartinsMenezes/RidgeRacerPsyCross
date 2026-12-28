/* 0x80033584: Car: height, pitch and roll from the 4 corner heights (0x801733E0, car_wall_collide) */
/* From rr-decomp src/fn/func_80033584.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b, c, d; } Sus;
typedef struct { u8 _0[0x14]; s32 w14; u8 _18[8]; s32 w20; u8 _24[4]; s32 w28; u8 _2c[0x14]; s32 w40; u8 _44[0x60]; s32 wA4; u8 _a8[4]; s32 wAC; } Car;
extern Sus D_801733E0[]; extern s32 D_8012CF70;
s32 rsin(s32);
void car_suspension_update(Car *p) {
    Sus *s = D_801733E0;
    s32 d, t, v;
    d = (s[0].b - s[1].b) + (s[2].b - s[3].b);
    p->w28 -= d * 4;
    if (d >= 5) p->wAC += d * p->wA4 / 64;
    t = (s[0].b + s[1].b + s[2].b + s[3].b) * 30 / 100;
    p->w14 += t;
    p->w40 += t;
    d = (s[0].b - s[2].b) + (s[1].b - s[3].b);
    D_8012CF70 = -d * 4;
    p->w20 += D_8012CF70;
    v = rsin(p->w28) / 64;
    if (v < 0) v = -v;
    p->w14 += v;
}
