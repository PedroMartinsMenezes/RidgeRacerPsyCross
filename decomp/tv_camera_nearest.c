/* 0x8002BA20: Camera: the trackside camera (list D_80173180, 16 bytes each, track position at +0xC, ends -1) nearest the car along the track */
/* From rr-decomp src/fn/func_8002BA20.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b, c, d; } Node;
typedef struct { u8 _0[8]; s32 w8; } Car;
extern Node *D_80173180;
s32 track_pos_absdiff(s32, s32);
s32 tv_camera_nearest(Car *p) {
    Node *n = D_80173180;
    s32 best = 0;
    s32 i = 1;
    s32 bd = track_pos_absdiff(p->w8, n->d);
    s32 d;
    for (n++; n->d != -1; n++, i++) {
        d = track_pos_absdiff(p->w8, n->d);
        if (d < bd) {
            best = i;
            bd = d;
        }
    }
    return best;
}
