/* 0x80029560: HUD (unused, no caller): hud_add_sprite semi-transparent and unshaded */
/* From rr-decomp src/fn/func_80029560.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SPRT;
void SetSprt(SPRT *); void SetShadeTex(void *, s32); void SetSemiTrans(void *, s32); void AddPrim(void *, void *);
SPRT *unused_hud_add_sprite_blend(void *ot, SPRT *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c) {
    SetSprt(p);
    SetShadeTex(p, 1);
    SetSemiTrans(p, 1);
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
    p->u0 = u;
    p->v0 = v;
    p->clut = ((c / 16 + 0x1E0) << 6) + (c & 0xF);
    AddPrim(ot, p++);
    return p;
}
