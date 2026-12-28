/* 0x8001D2C8: Menu: a box (two sprites and a semi-transparent tile) at (x, y), fading with a level */
/* From rr-decomp src/fn/func_8001D2C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_tile(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *menu_box_draw(void *ot, void *p, s32 x, s32 y, s32 n) {
    p = hud_add_sprite(ot, p, x, y - 16, 0x90, 0x20, 0x70, (16 - n * 4) * 8, 0x4C - n);
    p = hud_add_sprite(ot, p, x, y + 16, 0x90, 0x20, 0x70, 0x40, 0x4D);
    return hud_add_tile(ot, p, x + 8, y - 8, 0x90, 0x40, 0, 8, 0x20);
}
