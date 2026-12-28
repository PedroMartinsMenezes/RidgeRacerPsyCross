/* 0x800373BC: Track: signed difference of two track positions, the short way round the lap */
/* From rr-decomp src/fn/func_800373BC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_801E90E0;
s32 track_pos_diff(s32 a, s32 b) {
    s32 n = D_801E90E0;
    s32 t, len, d, fwd;
    t = n << 16;
    a = (a + t) % (len = n << 8);
    b = (b + t) % len;
    fwd = a < b;
    if (fwd) d = b - a; else d = a - b;
    if (d > (n << 7)) {
        d = len - d;
        fwd = !fwd;
    }
    return fwd ? d : -d;

}
