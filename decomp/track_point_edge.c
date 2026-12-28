/* 0x800178A0: Track: a track point relative to pos and its edge (width +0xE along the normal of the heading +0xA) */
/* From rr-decomp src/fn/func_800178A0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 w0, w4; s16 _8; s16 hA; s16 _c; s16 hE; } Seg;
extern s32 D_801733A0;
s32 rcos(s32); s32 rsin(s32);
void track_point_edge(V3 *pos, Seg *s, V3 *o1, V3 *o2) {
    s32 r = s->hE * 2;
    s32 k;
    o1->x = D_801733A0 - s->w0 / 16384 - pos->x;
    k = 0x800;
    o1->z = s->w4 / 16384 - pos->z;
    o2->x = rcos(k - s->hA) * r / 4096 / 16 / 2 + o1->x;
    o2->z = o1->z - rsin(k - s->hA) * r / 4096 / 16 / 2;
    o1->x = o1->x;
    o1->z = o1->z;
    o2->x = o2->x;
    o2->z = o2->z;
}
