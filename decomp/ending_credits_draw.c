/* 0x8003F4B0: Ending: (t) the staff roll: the strings of 0x800757B0 (-2 = by D_8012CF50 from 0x80077360) scrolling up 16 px apart with a shadow */
/* From rr-decomp src/fn/func_8003F4B0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

/* the credits: guest addresses of the lines, -2 = the line for the ending
 * reached (D_80077360[D_8012CF50]), -1 = an empty line, 0 = the end */
extern u32 D_800757B0[];
extern u32 D_80077360[];
extern s32 D_8012CF50;      /* the ending */
void hud_label(s32 x, s32 y, char *text, s32 colour);

void ending_credits_draw(s32 y) {
    u32 *p; u32 s; s32 i, yy, t;
    if (y > 0x564) {
        y = 0x564;
    }
    for (p = D_800757B0, i = 0; *p != 0; i++, p++) {
        s = *p;
        if (s == (u32)-2) {
            s = D_80077360[D_8012CF50];
        }
        if (s != (u32)-1) {
            yy = i * 16 - (t = y - 0xF0);
            if ((u32)(yy + 7) < 0xFF) {             /* on screen */
                hud_label(0, yy, GADDR(char *, s), 0x64);
                hud_label(1, yy + 1, GADDR(char *, s), 0x11D);   /* shadow */
            }
        }
    }

}
