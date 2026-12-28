/* 0x8002721C: Track: heading at a track position (0x800 - angle_lerp of the points' +0xA); track points: D_801733D8, 20 bytes each, count D_801E90E0; a track position is index << 8 | fraction */
/* From rr-decomp src/fn/func_8002721C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0xA]; s16 hA; u8 _c[8]; } Seg;
extern s32 D_801E90E0; extern Seg *D_801733D8;
s32 angle_lerp(s32, s32, s32);
s32 track_heading_at(s32 a) {
 s32 m = D_801E90E0; s32 s = a >> 8; s32 t = m << 8; s32 i = (s + t) % m; s32 j; t++; s += t; j = s % m;
 return 0x800 - angle_lerp(D_801733D8[i].hA, D_801733D8[j].hA, a & 0xFF);
}
