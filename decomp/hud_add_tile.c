/* 0x800297D8: HUD: a semi-transparent TILE (x, y, w, h, colour) linked to ot; returns the next free packet */
/* From rr-decomp src/fn/func_800297D8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 w, h; } TILE;
void SetTile(TILE *); void SetSemiTrans(void *, s32); void AddPrim(void *, void *);
TILE *hud_add_tile(void *ot, TILE *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b) {
    SetTile(p);
    SetSemiTrans(p, 1);
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    AddPrim(ot, p++);
    return p;
}
