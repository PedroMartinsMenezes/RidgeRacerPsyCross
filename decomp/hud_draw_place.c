/* 0x8002A28C: HUD: (ot, p, x, y, place) the finishing place in sprites: 1 its own sprite, 2 and 3 offset, 10 and above a second digit, then the digit and its suffix 32 px to the right; returns the new cursor */
/* From rr-decomp src/fn/func_8002A28C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_draw_place(void *ot, void *p, s32 x, s32 y, s32 n)
{
    if (n == 1) {
        p = hud_add_sprite(ot, p, x, y, 0x40, 0x20, 0xC0, 0x38, 0x73);
    } else if (n == 2) {
        p = hud_add_sprite(ot, p, x - 12, y, 0x58, 0x20, 0xA8, 0x58, 0x74);
    } else if (n == 3) {
        p = hud_add_sprite(ot, p, x - 8, y, 0x50, 0x20, 0xB0, 0x78, 0x75);
    } else if (n < 8) {
        p = hud_add_sprite(ot, p, x, y, 0x20, 0x20, n * 32, 0xC0, 0x76);
        p = hud_add_sprite(ot, p, x + 32, y, 0x20, 0x20, 0xA0, 0x38, 0x76);
    } else if (n < 10) {
        p = hud_add_sprite(ot, p, x, y, 0x20, 0x20, (n - 8) * 32, 0xE0, 0x76);
        p = hud_add_sprite(ot, p, x + 32, y, 0x20, 0x20, 0xA0, 0x38, 0x76);
    } else {
        p = hud_add_sprite(ot, p, x - 24, y, 0x20, 0x20, 0x20, 0xC0, 0x76);
        p = hud_add_sprite(ot, p, x, y, 0x20, 0x20, (n - 10) * 32, 0xC0, 0x76);
        p = hud_add_sprite(ot, p, x + 32, y, 0x20, 0x20, 0xA0, 0x38, 0x76);
    }
    return p;
}
