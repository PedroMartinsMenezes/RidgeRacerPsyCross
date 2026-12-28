/* 0x8002AF1C: Replay: (frame, car, car2) copies the recorded 40-byte frame D_8007C4F8 + frame*0x28 (race_record_frame) back into the two cars: position, height, rotation, track position */
/* From rr-decomp src/fn/func_8002AF1C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u16 h0; s16 h1; u16 h2; s16 h3, h4, h5, h6, h7; } Half;
typedef struct { Half a, b; s32 wa, wb; } Rec;
typedef struct { s16 _0; s16 h2; s32 _4; s32 w8; s32 _c; s32 w10, w14, w18, _1c, w20, w24, w28, _2c[3], w38, _3c, w40; } Obj;
extern Rec *D_8007C4F8; extern s32 D_801D7E88, D_801D77F8;
void replay_frame_load(s32 i, Obj *a, Obj *b) {
    Rec *r;
    a->h2 = D_801D7E88;
    b->h2 = D_801D77F8;
    r = &D_8007C4F8[i];
    a->w10 = r->a.h0;
    a->w14 = r->a.h1;
    a->w18 = r->a.h2;
    a->w40 = r->a.h3;
    a->w20 = r->a.h4;
    a->w24 = r->a.h5;
    a->w28 = r->a.h6;
    a->w38 = r->a.h7;
    b->w10 = r->b.h0;
    b->w14 = r->b.h1;
    b->w18 = r->b.h2;
    b->w40 = r->b.h3;
    b->w20 = r->b.h4;
    b->w24 = r->b.h5;
    b->w28 = r->b.h6;
    b->w38 = r->b.h7;
    a->w8 = r->wa;
    b->w8 = r->wb;
}
