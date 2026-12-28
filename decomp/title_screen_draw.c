/* 0x8001CFF8: Menu: the title screen's texts: a 112x16 sprite at (112, 162), '@ 1993 1994 NAMCO LTD.' at (72, 184), 'ALL RIGHTS RESERVED' at (80, 200), 'PUSH START BUTTON' at (96, 144) blinking every 4 frames */
/* From rr-decomp src/fn/func_8001CFF8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern u16  D_8007B1E8;     /* frame counter (blinks the text) */
extern char D_80010158[], D_80010170[], D_80010184[];

#define SCRATCH_CURSOR  (*GADDR(GPTR(DR_MODE) *, 0x1F800000))   /* next free primitive */

void title_screen_draw(void) {
    s32 unused[2];
    u_long *ot = &DB->ot[0x2DA];
    s32 tp = GetTPage(0, 0, 0x2C0, 0x100);
    DR_MODE *p = SCRATCH_CURSOR;
    p = (DR_MODE *)hud_add_sprite(ot, p, 0x70, 0xA2, 0x70, 0x10, 0, 0x70, 0x1B1);
    SetDrawMode(p, 0, 1, tp, &D_80077128);
    AddPrim(ot, p);
    SCRATCH_CURSOR = p + 1;
    hud_label(0x48, 0xB8, D_80010158, 0x64);
    hud_label(0x50, 0xC8, D_80010170, 0x64);
    if (D_8007B1E8 & 4) {
        hud_label(0x60, 0x90, D_80010184, 0x64);
    }
}
