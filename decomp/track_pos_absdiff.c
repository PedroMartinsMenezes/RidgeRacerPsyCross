/* 0x8002B974: Track: absolute difference of two track positions, the short way round the lap */
/* From rr-decomp src/fn/func_8002B974.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_801E90E0;
s32 track_pos_absdiff(s32 a, s32 b) {
 s32 m = D_801E90E0; s32 t, w, x, y, d; t = m << 16; a += t; w = m << 8; x = a % w; y = (b + t) % w;
 if (x < y) d = y - x; else d = x - y; if ((m << 7) < d) d = w - d; return d;
}
