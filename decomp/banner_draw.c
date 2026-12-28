/* 0x8003B388: Screen: (t) one textured POLY_FT4 255x32 across the screen (x 32..287) centred at y 112 from the texture page (576, 256), v 96..128, CLUT 0x7ACC: it opens to 32 px high over the first frames and closes from frame 195 to 210 */
/* From rr-decomp src/fn/func_8003B388.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
extern u8 *D_8012CF68;      /* the frame buffer block (ordering table first) */
void SetPolyFT4(POLY_FT4 *p);
void SetShadeTex(void *p, s32 tge);
u16  GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void AddPrim(void *ot, void *p);

#define SCRATCH_CURSOR  (*GADDR(GPTR(POLY_FT4) *, 0x1F800000))   /* next free primitive */

/* the banner (256x32 at y 0x70), opening and closing with h */
void banner_draw(s32 h) {
    s32 y = 0x70;
    u8 *ot = D_8012CF68 + 0xB6C;
    s32 x = 0x20;
    s32 v = 0x60;
    POLY_FT4 *p;
    s32 hh;
    if (h >= 0xC3) {
        h = (0xD2 - h) * 2;
    }
    hh = h;
    if (hh > 0x20) {
        hh = 0x20;
    }
    p = SCRATCH_CURSOR;
    y -= hh / 2;
    SetPolyFT4(p);
    SetShadeTex(p, 1);
    p->x0 = x;
    p->y0 = y;
    p->x1 = 0x11F;
    p->y1 = y;
    p->x2 = 0x20;
    p->y2 = y + hh;
    p->x3 = 0x11F;
    p->y3 = y + hh;
    p->u0 = 0;
    p->v0 = v;
    p->u1 = 0xFF;
    p->v1 = v;
    p->u2 = 0;
    p->v2 = 0x80;
    p->u3 = 0xFF;
    p->v3 = 0x80;
    p->tpage = GetTPage(0, 0, 0x240, 0x100);
    p->clut = 0x7ACC;
    AddPrim(ot, p++);
    SCRATCH_CURSOR = p;
}
