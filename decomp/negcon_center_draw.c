/* 0x8002FE90: Menu: the NeGcon centre screen's 2D: a title sprite (88x32) and 13 sprites from the table 0x80074594 (14 bytes each), a dark box tile at (24, 168) */
/* From rr-decomp src/fn/func_8002FE90.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s16 x, y, w, h, u, v, c; } Item;
extern Item D_80074594[13];     /* the NeGcon picture's pieces */
DR_MODE *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

void negcon_center_draw(void) {
    u_long *ot = &DB->ot[0x2DA];
    s32 tp = GetTPage(0, 0, 0x380, 0x100);
    s32 x0 = 0x28;
    s32 y0 = 0xB0;
    Item *it = D_80074594;
    s32 i = 0;
    DR_MODE *p = SCRATCH_CURSOR;
    p = (DR_MODE *)hud_add_sprite(ot, p, 0x74, 0x20, 0x58, 0x20, 0, 0x40, 0x1D2);
    for (; i < 13; i++, it++) {
        p = (DR_MODE *)hud_add_sprite(ot, p, x0 + it->x, y0 + it->y, it->w, it->h, it->u, it->v, it->c);
    }
    p = hud_add_tile(ot, p, 0x18, 0xA8, 0x110, 0x38, 0, 0, 0);
    SetDrawMode(p, 0, 1, tp, &D_80077128);
    AddPrim(ot, p);
    SCRATCH_CURSOR = p + 1;
}
