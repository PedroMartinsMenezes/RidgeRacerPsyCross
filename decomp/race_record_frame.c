/* 0x8002AE14: Race: one 40-byte frame of two cars (position, height, rotation, track position) into the buffer at D_8007C4F8 */
/* From rr-decomp src/fn/func_8002AE14.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 h[16]; s32 a, b; } Rec;
typedef struct { u8 _0[8]; s32 w8; u8 _c[4]; s16 h10; u8 _12[2]; s16 h14; u8 _16[2]; s16 h18; u8 _1a[6]; s16 h20; u8 _22[2]; s16 h24; u8 _26[2]; s16 h28; u8 _2a[0xE]; s16 h38; u8 _3a[6]; s16 h40; } Obj;
extern Rec *D_8007C4F8; typedef struct { s16 id; s16 v; } CarHd;
extern CarHd D_8007C258, D_801E9250; extern s32 D_801D7E88, D_801D77F8;
void race_record_frame(s32 i, Obj *a, Obj *b) {
    s32 x = D_8007C258.v;
    s32 y = D_801E9250.v;
    Rec *r = &D_8007C4F8[i];
    D_801D7E88 = x;
    D_801D77F8 = y;
    r->h[0] = a->h10;
    r->h[1] = a->h14;
    r->h[2] = a->h18;
    r->h[3] = a->h40;
    r->h[4] = a->h20;
    r->h[5] = a->h24;
    r->h[6] = a->h28;
    r->h[7] = a->h38;
    r->h[8] = b->h10;
    r->h[9] = b->h14;
    r->h[10] = b->h18;
    r->h[11] = b->h40;
    r->h[12] = b->h20;
    r->h[13] = b->h24;
    r->h[14] = b->h28;
    r->h[15] = b->h38;
    r->a = a->w8;
    r->b = b->w8;
}
