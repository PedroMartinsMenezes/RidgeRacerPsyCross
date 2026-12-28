/* 0x80014B5C: Sound (guessed: the crowd at the start): before the race the keyed loops 0x801D3540 / 0x801D3546 get louder near the point (0x6991, 0xA23A) */
/* From rr-decomp src/fn/func_80014B5C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0x10]; s32 x; s32 _14; s32 z; } Car;
extern s16 D_801D9060, D_801D3548, D_801D3542;
s32 isqrt(s32);
void crowd_sound_update(Car *p) {
    s32 dx, dz, v;
    if (D_801D9060 < 3) {
        dx = 0x6991 - p->x;
        dz = 0xA23A - p->z;
        v = 80 - (isqrt(dx * dx / 4 + dz * dz / 4) >> 10);
        if (v > 40) v = 40;
        if (v < 0) v = 0;
        D_801D3542 = D_801D3548 = v;
    } else {
        D_801D3548 = 0;
        D_801D3542 = 0;
    }
}
