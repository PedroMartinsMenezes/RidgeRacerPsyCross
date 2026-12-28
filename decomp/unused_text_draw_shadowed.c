/* 0x80028888: Text (unused, no caller): hud_label and a black semi-transparent copy 2 px down-right (8x8 font, CLUT (0, 480)) */
/* From rr-decomp src/fn/func_80028888.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } SPRT_8;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
extern u8 *D_8012CF68;      /* the frame buffer block (ordering table first) */
extern u8  D_80077128[];
extern u8  D_8005F4A0[];    /* the 8x8 font: each character's cell (u, v in 8s) */
void hud_label(s32 x, s32 y, u8 *s, s32 colour);
void SetSprt8(SPRT_8 *p);
void SetSemiTrans(void *p, s32 abe);
u16  GetClut(s32 x, s32 y);
void AddPrim(void *ot, void *p);
u16  GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void SetDrawMode(void *p, s32 dfe, s32 dtd, s32 tpage, void *tw);

#define SCRATCH_CURSOR  (*GADDR(GPTR(SPRT_8) *, 0x1F800000))   /* next free primitive */

/* hud_label with a dark shadow 2 pixels down-right */
void unused_text_draw_shadowed(s32 x, s32 y, u8 *s, s32 colour) {
    SPRT_8 *q, *p;
    s32 k, u, v;
    u8 *t;
    hud_label(x, y, s, colour);
    q = SCRATCH_CURSOR;
    x += 2;
    y += 2;
    p = q;
    while (*s) {
        k = *s++ - 0x20;
        if (k) {
            u = D_8005F4A0[k * 2] * 8;
            v = D_8005F4A0[k * 2 + 1] * 8;
            SetSprt8(q);
            SetSemiTrans(q, 1);
            p->r0 = 0;
            p->g0 = 0;
            p->b0 = 0;
            p->x0 = x;
            p->y0 = y;
            p->u0 = u;
            p->v0 = v;
            p->clut = GetClut(0, 0x1E0);
            AddPrim(D_8012CF68 + 0xB6C, p++);
            q++;
        }
        x += 8;
    }
    SetDrawMode(q, 0, 1, GetTPage(0, 0, 0x140, 0), D_80077128);
    AddPrim(D_8012CF68 + 0xB6C, q);
    *GADDR(GPTR(DR_MODE) *, 0x1F800000) = (DR_MODE *)q + 1;
}
