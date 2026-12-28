/* 0x80020D6C: Rivals: (car, i, table) the car's driving parameters +0xF8..+0x110 from the 24-byte entry D_800739E0[table[i]] (some * 8); all zero when the car +0 is 0 (from rivals_init) */
/* From rr-decomp src/fn/func_80020D6C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b, c, d, e, f; } Prm;
typedef struct { s16 h0; u8 _2[0xF8 - 2]; s32 wF8, wFC, w100, _104, w108, w10C, w110; } Car;
extern Prm D_800739E0[];
void rival_load_params(Car *p, s16 idx, s32 *tbl) {
    s32 k = tbl[idx];
    p->wF8 = D_800739E0[k].a << 3;
    p->wFC = D_800739E0[k].b;
    p->w100 = D_800739E0[k].c;
    p->w108 = D_800739E0[k].d;
    p->w10C = D_800739E0[k].e << 3;
    p->w110 = D_800739E0[k].f << 3;
    if (p->h0 == 0) {
        p->w100 = 0;
        p->wFC = 0;
        p->wF8 = 0;
        p->w110 = 0;
        p->w10C = 0;
        p->w108 = 0;
    }
}
