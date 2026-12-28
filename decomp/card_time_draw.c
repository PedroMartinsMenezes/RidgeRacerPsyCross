/* 0x8003E2D4: Text: a save's time (6 digit characters of its card file name) in the 16x16 font, with the minute / second marks */
/* From rr-decomp src/fn/func_8003E2D4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

/* jtbl: jtbl_800109A0 */
extern u8 D_800754A8[][2];  /* the 16x16 font: each character's cell (u, v in 16s) */
extern u8 D_80075534[];     /* the text: "00'00"00" */

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

/* a save's best time (six digits) in the 16x16 font */
void card_time_draw(s32 x, s32 y, u8 *d, s32 colour) {
    u_long *ot = &DB->ot[0x2DA];
    s32 tp = GetTPage(0, 0, 0x340, 0x100);
    DR_MODE *p;
    s32 k;
    D_80075534[0] = d[0];
    D_80075534[2] = d[1];
    D_80075534[3] = d[2];
    D_80075534[5] = d[3];
    D_80075534[6] = d[4];
    D_80075534[7] = d[5];
    d = D_80075534;
    p = SCRATCH_CURSOR;
    while ((k = *d++)) {
        switch (k) {
        case ' ':
        default:
            x += 16;
            break;
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            k -= 0x20;
            p = (DR_MODE *)hud_add_sprite(ot, p, x, y, 16, 16, D_800754A8[k][0] * 16, D_800754A8[k][1] * 16, colour);
            x += 16;
            break;
        case '\'':
            x -= 1;
            k -= 0x20;
            p = (DR_MODE *)hud_add_sprite(ot, p, x, y, 16, 16, D_800754A8[k][0] * 16, D_800754A8[k][1] * 16, colour);
            x += 8;
            break;
        case '"':
            x -= 2;
            k -= 0x20;
            p = (DR_MODE *)hud_add_sprite(ot, p, x, y, 16, 16, D_800754A8[k][0] * 16, D_800754A8[k][1] * 16, colour);
            x += 10;
            break;
        }
    }
    SetDrawMode(p, 0, 1, tp, &D_80077128);
    AddPrim(ot, p);
    SCRATCH_CURSOR = p + 1;
}
