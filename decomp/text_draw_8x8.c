/* 0x800286FC: Text: (x, y, string, clut row, level) the 8x8 font (glyph table 0x8005F4A0, page (320, 0), CLUT y 480) as SPRT_8 of grey level into DB + 0xB6C; used by the loading minigame */
/* From rr-decomp src/fn/func_800286FC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } SPRT_8;
extern u8 D_8005F4A0[];     /* the 8x8 font: each character's cell (u, v in 8s) */
void SetSprt8(SPRT_8 *p);

#define SCRATCH_CURSOR  (*GADDR(GPTR(SPRT_8) *, 0x1F800000))   /* next free primitive */

/* hud_label with a brightness: the sprites shaded by col */
void text_draw_8x8(s32 x, s32 y, u8 *s, s32 colour, s32 col) {
    SPRT_8 *q, *p;
    s32 k, u, v;
    s32 clut = ((colour / 16 + 0x1E0) << 6) + (colour & 0xF);
    q = SCRATCH_CURSOR;
    p = q;
    while (*s) {
        k = *s++ - 0x20;
        if (k) {
            u = D_8005F4A0[k * 2] * 8;
            v = D_8005F4A0[k * 2 + 1] * 8;
            SetSprt8(q);
            p->x0 = x;
            p->y0 = y;
            p->u0 = u;
            p->v0 = v;
            p->r0 = col;
            p->g0 = col;
            p->b0 = col;
            p->clut = clut;
            AddPrim(&DB->ot[0x2DB], p++);
            q++;
        }
        x += 8;
    }
    SetDrawMode((DR_MODE *)q, 0, 1, GetTPage(0, 0, 0x140, 0), &D_80077128);
    AddPrim(&DB->ot[0x2DB], q);
    *GADDR(GPTR(DR_MODE) *, 0x1F800000) = (DR_MODE *)q + 1;
}
