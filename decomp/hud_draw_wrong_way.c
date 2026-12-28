/* 0x80029FB0: HUD: the wrong-way warning (car_wrong_way, from game_race_loop): a 72x16 sprite at (124, y + 72) from CLUT 0x77 over two black 112x24 tiles, y = -24 in camera mode 3 */
/* From rr-decomp src/fn/func_80029FB0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

DR_MODE *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

void hud_draw_wrong_way(s32 y) {
    u_long *ot = &DB->ot[0x2DB];
    DR_MODE *p = SCRATCH_CURSOR;
    p = (DR_MODE *)hud_add_sprite(ot, p, 0x7C, y + 0x48, 0x48, 0x10, 0, 0x40, 0x77);
    p = hud_add_tile(ot, p, 0x68, y + 0x44, 0x70, 0x18, 0, 0, 0);
    p = hud_add_tile(ot, p, 0x68, y + 0x44, 0x70, 0x18, 0, 0, 0);
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 0x140, 0), &D_80077128);
    AddPrim(&DB->ot[0x2DB], p);
    SCRATCH_CURSOR = p + 1;
}
