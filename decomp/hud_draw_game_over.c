/* 0x8002A0EC: HUD: (t) the time-over banner (race phases 5 / 6): a 176x32 POLY_FT4 from page (960, 256) that unfolds vertically (rcos(t * 128)), above y 112 */
/* From rr-decomp src/fn/func_8002A0EC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
extern u8 *D_8012CF68;      /* the frame buffer block (ordering table first) */
extern u8  D_80077128[];
s32   rcos(s32 a);
void  SetPolyFT4(POLY_FT4 *p);
void  AddPrim(void *ot, void *p);
u16   GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void  SetDrawMode(void *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void *dr_env_add_full(void *ot, void *dr);

/* GAME OVER: the plate turning in (t counts down to 0) */
void hud_draw_game_over(s32 t) {
    u8 *ot = D_8012CF68 + 0xB6C;
    s32 u = 0x40;
    s32 v = 0xE0;
    s32 w, y, h;
    POLY_FT4 *p;
    DR_MODE *dm;
    if (t < 0) {
        t = 0;
    }
    w = rcos(t << 7) * 88 / 4096;
    p = *GADDR(GPTR(POLY_FT4) *, 0x1F800000);
    SetPolyFT4(p);
    y = 0x70;
    p->x0 = 0xA0 - w;
    h = t + 0x20;
    p->y0 = y - h;
    p->x1 = w + 0xA0;
    p->y1 = y - h;
    p->x2 = 0xA0 - w;
    p->y2 = y;
    p->x3 = w + 0xA0;
    p->y3 = y;
    p->u0 = u;
    p->v0 = v;
    p->u1 = 0xEF;
    p->v1 = v;
    p->u2 = 0x40;
    p->v2 = 0xFF;
    p->u3 = 0xEF;
    p->v3 = 0xFF;
    p->tpage = 5;
    p->clut = 0x7ACB;
    if (w > 0) {
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
    } else {                    /* edge on: darker */
        p->r0 = 0x40;
        p->g0 = 0x40;
        p->b0 = 0x40;
    }
    AddPrim(ot, p++);
    dm = (DR_MODE *)p;
    SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x3C0, 0x100), D_80077128);
    AddPrim(ot, dm);
    dm++;
    *GADDR(GPTR(DR_MODE) *, 0x1F800000) = dm;
    *GADDR(GPTR(void) *, 0x1F800000) = dr_env_add_full(ot, dm);
}
