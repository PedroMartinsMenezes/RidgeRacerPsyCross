/* 0x80037F64: Objects: picks one of the helicopter's two scripts at random (0x80074D94) and resets it */
/* From rr-decomp src/fn/func_80037F64.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s32 a, b; s16 script; } Heli;
extern Heli D_801D80A8;
extern s32 D_80074D94[2];   /* the two start values */
extern s32 D_8012CDE8, D_801D811C, D_801D8120;
s32 rand(void);

void heli_reset(void) {
    Heli *h = &D_801D80A8;
    s32 t = D_80074D94[rand() & 1];
    D_801D80A8.script = -1;
    D_801D811C = 0;
    D_801D8120 = 0;
    D_8012CDE8 = 0;
    h->a = h->b = t;
}
