/* 0x8001FC58: Named in the function tree (NumPad9) */
/* From rr-decomp src/fn/func_8001FC58.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u32 ot[0x2DC]; } DBuf;
extern DBuf *D_8012CF68;    /* the frame buffer block (ordering table first) */
extern RECT  D_80077128;    /* draw-mode clip */
u16  GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
void SetShadeTex(void *p, s32 tge);
void AddPrim(void *ot, void *p);

typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
void SetPolyFT4(POLY_FT4 *p);

#define SCRATCH_CURSOR  (*GADDR(GPTR(POLY_FT4) *, 0x1F800000))   /* next free primitive */

/* one 24x24 digit (n % 10) as a textured quad */
void hud_draw_sprite(s32 x, s32 y, s32 n, s32 colour) {
    POLY_FT4 *p = SCRATCH_CURSOR;
    s32 u, v;
    SetPolyFT4(p);
    n %= 10;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 24;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 24;
    p->x3 = x + 24;
    p->y3 = y + 24;
    u = n * 24;
    v = 0x98;
    p->clut = ((colour / 16 + 0x1E0) << 6) + (colour & 0xF);
    p->tpage = GetTPage(0, 0, 0x140, 0);
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 24;
    p->v1 = v;
    p->u2 = u;
    p->v2 = 0xB0;
    p->u3 = u + 24;
    p->v3 = 0xB0;
    SetShadeTex(p, 1);
    AddPrim(&D_8012CF68->ot[0x2DA], p++);
    SCRATCH_CURSOR = p;
}
