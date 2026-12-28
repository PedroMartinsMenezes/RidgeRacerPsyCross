/* 0x8003F33C: Ending: puts the 12 cars (D_801E9250, 0x114 bytes each) at their places from 0x8007556C (20 bytes each), speed 0x2000 */
/* From rr-decomp src/fn/func_8003F33C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b, c, d; } Q4;
typedef struct { Q4 q; s16 e; s16 pad; } Ent;
typedef struct {
    s16 on; s16 id; s32 _4; s32 w8; s32 _c; Q4 q; s32 w20; s32 w24; s32 w28; s32 _2c[5]; s32 w40; s32 _44[5]; s32 w58; u8 _5c[0x114 - 0x5C];
} Obj;
extern Ent D_8007556C[];
void ending_cars_place(Obj *p) {
    s32 i;
    Ent *t = D_8007556C;
    for (i = 0; i < 12; i++, p++, t++) {
        if ((p->on = (i < 12))) {
            p->w58 = 1;
            p->q = t->q;
            p->w20 = 0;
            p->w28 = 0;
            p->w24 = t->q.d;
            p->w40 = p->q.b;
            p->id = t->e;
            p->w8 = 0x2000;
        }
    }
}
