/* 0x80012FE4: Render: SetColorMatrix of the default colours (0x8012D090) dimmed by a tunnel factor */
/* From rr-decomp src/fn/func_80012FE4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern MATRIX D_8012D090;   /* the course's colour matrix */
void SetColorMatrix(MATRIX *m);

/* the colour matrix darkened in a tunnel: rows 1 and 2 by a / 2 and 3a / 4 (of 0x100) */
void tunnel_light_set(s32 a) {
    MATRIX m;
    s32 t;
    s32 k;
    m = D_8012D090;
    t = 0x100 - a / 2;
    k = 0x100;
    m.m[1][0] = m.m[1][0] * t / 256;
    m.m[1][1] = m.m[1][1] * t / 256;
    m.m[1][2] = m.m[1][2] * t / 256;
    t = k - a * 3 / 4;
    m.m[2][0] = m.m[2][0] * t / 256;
    m.m[2][1] = m.m[2][1] * t / 256;
    m.m[2][2] = m.m[2][2] * t / 256;
    SetColorMatrix(&m);
}
