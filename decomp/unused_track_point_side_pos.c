/* 0x80017A14: Track (unused): (origin, track point, out) a point beside a track point (x mirrored about D_801733A0, z), moved half the width +0xE across the heading +0xA, relative to origin */
/* From rr-decomp src/fn/func_80017A14.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 w0, w4; s16 _8; s16 hA; s16 _c; s16 hE; } Seg;
extern s32 D_801733A0;
s32 rcos(s32); s32 rsin(s32);
void unused_track_point_side_pos(V3 *pos, Seg *s, V3 *out) {
    s32 k = 0x800;
    s32 r = s->hE * 2;
    s32 c = rcos(k - s->hA);
    out->x = D_801733A0 - s->w0 / 16384 - pos->x - c * r / 4096 / 16 / 2;
    c = rsin(k - s->hA);
    out->z = s->w4 / 16384 - pos->z + c * r / 4096 / 16 / 2;
    out->x = out->x;
    out->z = out->z;
}
