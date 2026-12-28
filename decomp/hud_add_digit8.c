/* 0x8001FDB0: HUD: (p, x, y, digit, clut_index) one SPRT_8 at p (u = (digit + 12) * 8, v = 16, clut at VRAM (16*(i%16), 480+i/16)), AddPrim(&DB->ot[0x2DB], p); returns p + 0x20 (0x10 past the sprite) */
/* From rr-decomp src/fn/func_8001FDB0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } SPRT_8;
extern u8 *D_8012CF68;      /* the frame buffer block (ordering table first) */
void SetSprt8(SPRT_8 *p);
void SetShadeTex(void *p, s32 tge);
void AddPrim(void *ot, void *p);

SPRT_8 *hud_add_digit8(SPRT_8 *p, s32 x, s32 y, s32 digit, s32 colour) {
    SetSprt8(p);
    SetShadeTex(p, 1);
    p->x0 = x;
    p->y0 = y;
    p->u0 = (digit + 12) * 8;
    p->v0 = 16;
    p->clut = ((colour / 16 + 0x1E0) << 6) + (colour & 0xF);
    AddPrim(D_8012CF68 + 0xB6C, p++);
    return p + 1;
}
