/* 0x80028A0C: Rendering: (sprt, x, y, w, h, u, v, clut) SetSprt, position, size, texture coordinates, CLUT from an index (x = (clut & 15) * 16, y = 480 + clut / 16), SetShadeTex(1) */
/* From rr-decomp src/fn/func_80028A0C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SPRT;
void SetSprt(SPRT *); void SetShadeTex(void *, s32); u16 GetClut(s32, s32);
void sprt_setup(SPRT *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c) {
    SetSprt(p);
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
    p->u0 = u;
    p->v0 = v;
    p->clut = GetClut((c & 0xF) << 4, c / 16 + 0x1E0);
    SetShadeTex(p, 1);
}
