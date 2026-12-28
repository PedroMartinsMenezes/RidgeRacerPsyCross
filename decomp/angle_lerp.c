/* 0x800177B8: Math: (a, b, t 0..256) interpolation of two 0x1000-per-turn angles the short way round */
/* From rr-decomp src/fn/func_800177B8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
/* blend two 12-bit angles: (a * (256 - t) + b * t) / 256, taking the short way round */
s32 angle_lerp(s32 a, s32 b, s32 t) {
    s32 u;
    a &= 0xFFF;
    b &= 0xFFF;
    u = 0x100 - t;
    if (b < a) {
        if (a - b > 0x800) b += 0x1000;
    } else {
        if (b - a > 0x800) a += 0x1000;
    }
    return ((a * u + b * t) / 256) & 0xFFF;
}
