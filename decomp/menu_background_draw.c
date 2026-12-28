/* 0x8001EF54: Menu: the background picture, 4 x 2 sprites of 80 x 120 from the texture page at (0x300, 0x100) in the deepest OT entry */
/* From rr-decomp src/fn/func_8001EF54.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

/* the menus' tiled background, 4 x 2 sprites of 0x50 x 0x78, at the back of the ordering table */
void menu_background_draw(s32 colour) {
    u_long *ot = &DB->ot[0x1C];
    s32 i, j;
    s32 tp = GetTPage(0, 0, 0x300, 0x100);
    DR_MODE *p = SCRATCH_CURSOR;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            p = (DR_MODE *)hud_add_sprite(ot, p, i * 0x50, (j * 15) * 8, 0x50, 0x78, ((i + j) & 1) * 0x50, 0x88, colour);
        }
    }
    SetDrawMode(p, 0, 1, tp, &D_80077128);
    AddPrim(ot, p);
    SCRATCH_CURSOR = p + 1;
}
