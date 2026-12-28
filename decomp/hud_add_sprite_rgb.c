/* 0x8002935C: HUD: hud_add_sprite with a colour (r, g, b as the last three arguments), skipped (packet not used) when the colour is black; used by the loading minigame */
/* From rr-decomp src/fn/func_8002935C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SPRT;
void SetSprt(SPRT *); void AddPrim(void *, void *);
SPRT *hud_add_sprite_rgb(void *ot, SPRT *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c, s32 r, s32 g, s32 b) {
    if (r == 0 && g == 0 && b == 0) return p;
    SetSprt(p);
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
    p->u0 = u;
    p->v0 = v;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    p->clut = ((c / 16 + 0x1E0) << 6) + (c & 0xF);
    AddPrim(ot, p++);
    return p;
}
