/* 0x800310C8: Menu: a message centred in white tiles (text_draw_font16) */
/* From rr-decomp src/fn/func_800310C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

DR_MODE *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void text_draw_font16(s32 x, s32 y, char *text, s32 colour);

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

/* a centred message in the 16x16 font over a box (two subtractive tiles) */
void message_box_draw(char *s, s32 colour) {
    s32 n = 0, m;
    s32 h = 24;
    u_long *ot = &DB->ot[0x2DA];
    char *q;
    s32 w, h2, col, x, y;
    DR_MODE *p;
    if (*s) {
        q = s;
        do {
            q++;
            n++;
        } while (*q);
    }
    m = n + 2;
    text_draw_font16(0xB0 - m * 8, 0x70, s, colour);
    w = m * 16;
    h2 = h * 2;
    col = 0xFF;
    x = 0xA0 - m * 8;
    y = 0x78 - h;
    p = SCRATCH_CURSOR;
    p = hud_add_tile(ot, p, x, y, w, h2, col, col, col);
    p = hud_add_tile(ot, p, x, y, w, h2, col, col, col);
    SetDrawMode(p, 0, 1, GetTPage(0, 2, 0x140, 0), &D_80077128);
    AddPrim(ot, p);
    SCRATCH_CURSOR = p + 1;
}
