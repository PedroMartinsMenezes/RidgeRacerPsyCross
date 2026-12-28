/* 0x8003E128: Text: a string in the 16x16 font (texture page (0x340, 0x100), cells at 0x800754A8) at (x, y); colour -1 cycles 0x80075528; ends with a draw mode */
/* From rr-decomp src/fn/func_8003E128.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern u8  D_800754A8[][2];     /* each character's cell (u, v in 16s) */
extern s16 D_80075528[];        /* the colours cycled when colour is -1 */

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

void text_draw_font16(s32 x, s32 y, u8 *s, s32 colour) {
    u_long *ot = &DB->ot[0x2DA];
    s32 tp = GetTPage(0, 0, 0x340, 0x100);
    DR_MODE *p = SCRATCH_CURSOR;

    s32 k, cl;
    for (; (k = *s++); x += 16) {
        if (k == ' ') {
            continue;
        }
        k -= 0x20;
        if (colour != -1) {
            cl = colour;
        } else {
            cl = D_80075528[k % 6];
        }
        p = (DR_MODE *)hud_add_sprite(ot, p, x, y, 16, 16, D_800754A8[k][0] * 16, D_800754A8[k][1] * 16, cl);
    }
    SetDrawMode(p, 0, 1, tp, &D_80077128);
    AddPrim(ot, p);
    SCRATCH_CURSOR = p + 1;
}
