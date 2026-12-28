/* 0x80029BBC: HUD: (t) the start signal panel from frame 60 to 299 (t - 90 drives it): a 104x64 panel at (192,48) with the countdown digit at (266,62) (one step per 30 frames), a 57x8 label, two rows of three 16x16 lamps (y 86 and 59) whose colour changes from t - 90 = 120, over a semi-transparent black box (188,44)-(300,116); called @80014EBC, @800150DC, @80015180 */
/* From rr-decomp src/fn/func_80029BBC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } POLY_F4;
extern u32 *D_8012CF68;     /* the frame buffer block (ordering table first) */
extern s16  D_800740B0[], D_800740A4[], D_8007408C[], D_80074098[];
extern u8   D_800740C8[], D_800740E8[];
extern s32  D_80077128[];
void *hud_add_sprite(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c);
u16   GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void  SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void  AddPrim(void *ot, void *p);
void  SetPolyF4(POLY_F4 *p);
void  SetSemiTrans(void *p, s32 abe);
#define SCR (*GADDR(GPTR(void) *, 0x1F800000))   /* the primitive cursor */

/* the start signal panel (frames 60..300 of the start): the countdown digit, the lights */
void hud_draw_start_signal(s32 t)
{
    u32 *ot = D_8012CF68 + 0x2DA;
    s32 x = 0xC0;
    s32 y = 0x30;
    s32 k, q, r, j, n, m, dx, i;
    void *p;
    POLY_F4 *g, *g2;
    DR_MODE *dm;
    if (t < 60) {
        return;
    }
    if (t < 90) {
        k = 0;
    } else {
        t -= 90;
        if (t >= 210) {
            return;
        }
        k = t;
    }
    p = SCR;
    p = hud_add_sprite(ot, p, x, y, 0x68, 0x40, 0, 0xA0, 0x199);
    m = k / 30;
    r = k % 30;
    j = r;
    if (k >= 136) {
        j = 15;
    }
    p = hud_add_sprite(ot, p, x + 0x4A, y + 14, 0x18, 0x20, D_800740B0[m] * 24, 0xE0, D_800740A4[D_800740C8[j]]);
    m = 7;
    if (k < 120) {
        m = D_800740E8[r];
    }
    p = hud_add_sprite(ot, p, x + 6, y + 0x1D, 0x39, 8, 0x68, m * 8 + 0xA0, 0x19B);
    m = k - 120;
    if (m < 0) {
        m = 0;
    } else if (m >= 5) {
        m = 4;
    }
    for (i = 0; i < 3; i++) {
        p = hud_add_sprite(ot, p, x + 7 + i * 20, y + 0x26, 16, 16, 0xA8, 0xA0, D_8007408C[m]);
    }
    m = (k - 120) / 2;
    if (m < 0) {
        m = 0;
    } else if (m >= 5) {
        m = 4;
    }
    for (i = 0; i < 3; i++) {
        p = hud_add_sprite(ot, p, x + 7 + i * 20, y + 0xB, 16, 16, 0xA8, 0xB0, D_80074098[m]);
    }
    g = (POLY_F4 *)p;
    SetPolyF4(g);
    SetSemiTrans(g, 1);
    g->x0 = x - 4; g->y0 = y - 4;
    g->x1 = x + 0x6C; g->y1 = y - 4;
    g->x2 = x - 4; g->y2 = y + 0x44;
    g->x3 = x + 0x6C; g->y3 = y + 0x44;
    g->r0 = 0; g->g0 = 0; g->b0 = 0;
    g2 = g + 1;
    AddPrim(ot, g);
    SetPolyF4(g2);
    SetSemiTrans(g2, 1);
    g[1].x0 = x - 4; g[1].y0 = y - 4;
    g[1].x1 = x + 0x6C; g[1].y1 = y - 4;
    g[1].x2 = x - 4; g[1].y2 = y + 0x44;
    g[1].x3 = x + 0x6C; g[1].y3 = y + 0x44;
    g[1].r0 = 0; g[1].g0 = 0; g[1].b0 = 0;
    AddPrim(ot, g2);
    g2 = g + 2;
    dm = (DR_MODE *)g2;
    p = 0; /* dead store: makes cse forget dm == p + 48 (keeps dm++ as addiu s0,s0,12) */
    SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x280, 0x100), D_80077128);
    g2 = 0; /* dead store: AddPrim gets old dm, not g2 */
    AddPrim(ot, dm++);
    SCR = dm;
}
