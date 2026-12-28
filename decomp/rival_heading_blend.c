/* 0x80023A8C: Rivals: blends the target headings by the position within the track point */
/* From rr-decomp src/fn/func_80023A8C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[0x6C];
    s32 heading;            /* +0x6C */
    s32 a70, a74, _78, a7C; /* +0x70.. the headings blended between */
} Rival;

extern s16 D_801D77B8;
s32 angle_lerp(s32 a, s32 b, s32 t, s32 c);

void rival_heading_blend(Rival *r, s32 t) {
    s32 x = r->a70, y = r->a74, z = r->a7C;
    if (D_801D77B8 == 0) {
        if (t > 0x80) {
            r->heading = 0x800 - angle_lerp(x, z, t - 0x80, z);
        } else {
            r->heading = 0x800 - angle_lerp(y, x, t + 0x80, z);
        }
    } else if (D_801D77B8 == 1) {
        if (t > 0x80) {
            r->heading = 0x800 - angle_lerp(x, y, t - 0x80, z);
        } else {
            r->heading = 0x800 - angle_lerp(z, x, t + 0x80, z);
        }
    }
}
