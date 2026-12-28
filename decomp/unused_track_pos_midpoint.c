/* 0x8002C404: Track (unused): the middle of two track positions (24.8) around the loop of D_801E90E0 points, taking the shorter way */
/* From rr-decomp src/fn/func_8002C404.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_801E90E0;
s32 unused_track_pos_midpoint(s32 a, s32 b) {
    s32 n = D_801E90E0;
    s32 t, len, x;
    t = n << 16;
    a = (a + t) % (len = n << 8);
    b = (b + t) % len;
    if (b < a) { x = a; a = b; b = x; }
    if (b - a > (n << 7)) return ((a + len + b) / 2 + t) % len;
    return (a + b) / 2;

}
