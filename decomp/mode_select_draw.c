/* -O0 */
/* 0x8003BE58: Menu: draws the three-way choice screen (the chosen one blinking) */
/* From rr-decomp src/fn/func_8003BE58.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern s32 D_801D7E60;      /* the mode under the cursor */
extern u16 D_80173310;      /* frame counter (blinks it) */
extern u8  D_801D35A9;      /* pad type (0x23: NeGcon) */
extern char D_800107A8[], D_800107BC[];
void *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);

#define SCRATCH_CURSOR  (*GADDR(GPTR(void) *, 0x1F800000))   /* next free primitive */

/* the mode select screen: title, three mode panels (the chosen one blinking), the controller line */
void mode_select_draw(void) {
    void *p;
    DR_MODE *dm;
    u_long *ot;
    s32 i;
    s32 unused;
    s32 tp;
    s32 c1;
    s32 c2;
    ot = &DB->ot[0x2DA];
    tp = GetTPage(0, 0, 0x300, 0x100);
    p = SCRATCH_CURSOR;
    p = hud_add_sprite(ot, p, 0x72, 0x18, 0x60, 0x18, 0xA0, 0xE8, 0xDB);
    p = hud_add_sprite(ot, p, 0x72, 0x18, 0x60, 0x18, 0xA0, 0xD0, 0xDC);
    p = hud_add_tile(ot, p, 0x7A, 0x20, 0x60, 0x18, 0, 0, 0);
    for (i = 0; i < 3; i++) {
        c1 = (D_801D7E60 == i && (D_80173310 & 8)) ? 0xDD : 0xF1;
        c2 = (D_801D7E60 == i && (D_80173310 & 8)) ? i + 0xDE : 0xF6;
        switch (i) {
        case 0:
            p = hud_add_sprite(ot, p, 0x1C, 0x58, 0x58, 0x10, 0xA0, 0x80, c2);
            p = hud_add_sprite(ot, p, 0x18, 0x40, 0x60, 0x40, 0xA0, 0x90, c1);
            break;
        case 1:
            p = hud_add_sprite(ot, p, 0xE0, 0x4C, 0x30, 0x18, 0, 0x20, c2);
            p = hud_add_sprite(ot, p, 0xD4, 0x63, 0x48, 0x18, 0, 0x38, c2);
            p = hud_add_sprite(ot, p, 0xC8, 0x40, 0x60, 0x40, 0xA0, 0x90, c1);
            break;
        case 2:
            p = hud_add_sprite(ot, p, 0x7C, 0x99, 0x48, 0x30, 0, 0x50, c2);
            p = hud_add_sprite(ot, p, 0x70, 0x90, 0x60, 0x40, 0xA0, 0x90, c1);
            break;
        }
    }
    p = hud_add_tile(ot, p, 0x20, 0x48, 0x60, 0x40, 0, 0, 0);
    p = hud_add_tile(ot, p, 0xD0, 0x48, 0x60, 0x40, 0, 0, 0);
    p = hud_add_tile(ot, p, 0x78, 0x98, 0x60, 0x40, 0, 0, 0);
    dm = (DR_MODE *)p;
    SetDrawMode(dm, 0, 1, tp, &D_80077128);
    AddPrim(ot, dm++);
    SCRATCH_CURSOR = dm;
    if (D_801D35A9 == 0x23) {
        hud_label(0x58, 0xDC, D_800107A8, 0x64);
        hud_label(0x59, 0xDD, D_800107A8, 0x11D);
    } else {
        hud_label(0x58, 0xDC, D_800107BC, 0x64);
        hud_label(0x59, 0xDD, D_800107BC, 0x11D);
    }
}
