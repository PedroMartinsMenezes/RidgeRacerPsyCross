/* 0x80029650: HUD: like hud_add_sprite as a textured quad (POLY_FT4), optionally mirrored, with its own texture page (the course map on the mirrored course) */
/* From rr-decomp src/fn/func_80029650.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } POLY_FT4;
void SetPolyFT4(POLY_FT4 *); void SetShadeTex(void *, s32); void AddPrim(void *, void *);
POLY_FT4 *hud_add_sprite_flip(void *ot, POLY_FT4 *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c, s32 tp) {
    SetPolyFT4(p);
    SetShadeTex(p, 1);
    if (u == 0) {
        p->x0 = x + w;
        p->y0 = y + h;
        p->x1 = x;
        p->y1 = y + h;
        p->x2 = x + w;
        p->y2 = y;
        p->x3 = x;
        p->y3 = y;
        p->u0 = u;
        p->v0 = v + h;
        p->u1 = u + w - 1;
        p->v1 = v + h;
        p->u2 = u;
        p->v2 = v;
        p->u3 = u + w - 1;
        p->v3 = v;
    } else {
        u--;
        p->x0 = x + w;
        p->y0 = y + h;
        p->x1 = x;
        p->y1 = y + h;
        p->x2 = x + w;
        p->y2 = y;
        p->x3 = x;
        p->y3 = y;
        p->u0 = u;
        p->v0 = v + h;
        p->u1 = u + w;
        p->v1 = v + h;
        p->u2 = u;
        p->v2 = v;
        p->u3 = u + w;
        p->v3 = v;
    }
    p->clut = ((c / 16 + 0x1E0) << 6) + (c & 0xF);
    p->tpage = tp;
    AddPrim(ot, p++);
    return p;
}
