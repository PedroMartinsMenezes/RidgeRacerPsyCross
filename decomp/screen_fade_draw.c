/* 0x8002A788: Rendering: (level, blend) a full-screen fade: a semi-transparent 320x240 TILE of grey `level` drawn with the semi-transparency mode `blend` (the draw mode's texture page: 1 adds = towards white, 2 subtracts = towards black); a level above 200 also lays a full white tile first and uses level - 200; replay_results_update fades out with (up to 320, 2) in its last 90 frames; also @80015714 and @8003FA44 */
/* From rr-decomp src/fn/func_8002A788.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 w, h; } TILE;
void SetTile(TILE *p);
void SetSemiTrans(void *p, s32 abe);

#define SCRATCH_CURSOR  (*GADDR(GPTR(TILE) *, 0x1F800000))   /* next free primitive */

/* a full-screen semi-transparent tile of brightness a (over 200: a white one first), blend mode t */
void screen_fade_draw(s32 a, s32 t) {
    u_long *ot = &DB->ot[0x2DB];
    TILE *p = SCRATCH_CURSOR;
    if (a > 200) {
        a -= 200;
        SetTile(p);
        SetSemiTrans(p, 1);
        p->x0 = 0;
        p->y0 = 0;
        p->w = 0x140;
        p->h = 0xF0;
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        AddPrim(ot, p++);
    }
    SetTile(p);
    SetSemiTrans(p, 1);
    p->x0 = 0;
    p->y0 = 0;
    p->w = 0x140;
    p->h = 0xF0;
    p->r0 = a;
    p->g0 = a;
    p->b0 = a;
    AddPrim(ot, p++);
    SetDrawMode((DR_MODE *)p, 0, 1, GetTPage(0, t, 0x140, 0), &D_80077128);
    AddPrim(ot, p);
    *GADDR(GPTR(DR_MODE) *, 0x1F800000) = (DR_MODE *)p + 1;
}
