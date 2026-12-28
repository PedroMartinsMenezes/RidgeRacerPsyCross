/* 0x8002F0D0: HUD: a LINE_F2 (semi-transparency as given) linked to ot; returns the next free packet */
/* From rr-decomp src/fn/func_8002F0D0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LINE_F2;
void SetLineF2(LINE_F2 *); void SetSemiTrans(void *, s32); void SetShadeTex(void *, s32); void AddPrim(void *, void *);
LINE_F2 *hud_add_line(void *ot, LINE_F2 *p, s32 semi, s32 x0, s32 y0, s32 x1, s32 y1, s32 r, s32 g, s32 b) {
    SetLineF2(p);
    SetSemiTrans(p, semi);
    SetShadeTex(p, 1);
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    AddPrim(ot, p++);
    return p;
}
