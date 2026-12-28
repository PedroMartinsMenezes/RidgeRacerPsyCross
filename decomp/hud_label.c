/* 0x80028578: Named in the function tree (NumPad9) */
/* From rr-decomp src/fn/func_80028578.c (MIT License, Copyright (c) 2026 kazuyette;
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

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } SPRT_8;
extern u8 D_8005F4A0[];     /* the 8x8 font: each character's cell (u, v in 8s) */
void SetSprt8(SPRT_8 *p);

#define SCRATCH_CURSOR  (*GADDR(GPTR(SPRT_8) *, 0x1F800000))   /* next free primitive */

/* a text line in the 8x8 font, one sprite per character (spaces skipped) */
void hud_label(s32 x, s32 y, u8 *s, s32 colour) {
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
            SetShadeTex(q, 1);
            p->x0 = x;
            p->y0 = y;
            p->u0 = u;
            p->v0 = v;
            p->clut = clut;
            AddPrim(&D_8012CF68->ot[0x2DB], p++);
            q++;
        }
        x += 8;
    }
    SetDrawMode((DR_MODE *)q, 0, 1, GetTPage(0, 0, 0x140, 0), &D_80077128);
    AddPrim(&D_8012CF68->ot[0x2DB], q);
    *GADDR(GPTR(DR_MODE) *, 0x1F800000) = (DR_MODE *)q + 1;
}
