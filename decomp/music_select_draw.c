/* -O0 */
/* 0x8003C84C: Menu: the music select buttons: three 24x16 sprites at y 200 (previous, OK, next; the one under the cursor D_801D77A0 brighter), a 272x32 tile under them, the draw mode, then func_8001D538 with the track number D_801D7610 + 1 */
/* From rr-decomp src/fn/func_8003C84C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern s32 D_801D77A0;      /* the button under the cursor */
extern s32 D_801D7610;      /* the track */
void *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void music_title_draw(s32 x, s32 y, s32 n);

#define SCRATCH_CURSOR  (*GADDR(GPTR(void) *, 0x1F800000))   /* next free primitive */

void music_select_draw(void) {
    void *p;
    DR_MODE *dm;
    u_long *ot;
    s32 tp;
    s32 c;
    ot = &DB->ot[0x2DA];
    tp = GetTPage(0, 0, 0x240, 0x100);
    p = SCRATCH_CURSOR;
    c = (D_801D77A0 == 0) ? 0xF0 : 0xEE;
    p = hud_add_sprite(ot, p, 0x20, 0xC8, 0x18, 0x10, 0, 0x20, c);     /* previous */
    c = (D_801D77A0 == 1) ? 0xF0 : 0xEC;
    p = hud_add_sprite(ot, p, 0x40, 0xC8, 0x18, 0x10, 0, 0, c);        /* OK */
    c = (D_801D77A0 == 2) ? 0xF0 : 0xED;
    p = hud_add_sprite(ot, p, 0x60, 0xC8, 0x18, 0x10, 0, 0x10, c);     /* next */
    p = hud_add_tile(ot, p, 0x18, 0xC0, 0x110, 0x20, 0, 0, 0);
    dm = (DR_MODE *)p;
    SetDrawMode(dm, 0, 1, tp, &D_80077128);
    AddPrim(ot, dm++);
    SCRATCH_CURSOR = dm;
    music_title_draw(0x80, 0xCC, D_801D7610 + 1);
}
