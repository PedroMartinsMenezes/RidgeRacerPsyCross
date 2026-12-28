/* 0x8001DE94: Menu: the chosen car's spec chart: a semi-transparent 4-point polygon from its stats (0x800593B0, 12 bytes per car), lines and the values (sprintf) */
/* From rr-decomp src/fn/func_8001DE94.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } POLY_F4;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { s16 x, y; } PT;
typedef struct { s16 h0, grip, accel, handling; s32 speed; } CarStats;
typedef struct { u8 p0[0xC]; GPTR(char) name; } CarModel;
extern s16      D_8007C25A;         /* the car chosen */
extern CarStats D_800593B0[];
extern CarModel D_80059228[];
extern s16      D_80059334[][5];
extern s32      D_8012CF68;         /* the frame buffer block (ordering table first) */
extern u8       D_80077128[];
extern char     D_80077180[];
void  SetPolyF4(POLY_F4 *p);
void  SetSemiTrans(void *p, s32 abe);
void  SetShadeTex(void *p, s32 tge);
void  AddPrim(void *ot, void *p);
void *hud_add_line(void *ot, void *p, s32 a, s32 x0, s32 y0, s32 x1, s32 y1, s32 r, s32 g, s32 b);
void *hud_add_sprite(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c);
void *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
u16   GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void  SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void  sprintf(char *buf, char *fmt, ...);
void  hud_label(s32 x, s32 y, char *text, s32 colour);

/* race setup: the car's spec chart (a diamond of speed, acceleration, grip, handling) and its name */
void car_spec_chart_draw(void)
{
    char buf[32];
    PT pt[4];
    s32 idx, i, x, y, n, t;
    POLY_F4 *p;
    void *ot, *q, *r;
    DR_MODE *dm;
    char *s;
    CarStats *st;

    idx = (D_8007C25A + 13) % 13;
    st = &D_800593B0[idx];
    t = (st->speed * 32 - 0xE20) / 0xE2;
    pt[0].x = 0xEC;
    pt[0].y = t + 0xBC;
    t = ((st->accel - 1000) * 3 / 2 + 1000) * 16 / 1000;
    pt[1].y = 0xBC;
    pt[1].x = t + 0xEC;
    t = -(((st->grip - 1000) * 3 / 2 + 1000) * 16) / 1000;
    pt[2].x = 0xEC;
    pt[2].y = t + 0xBC;
    t = -(((st->handling - 1000) * 3 / 2 + 1000) * 16) / 1000;
    pt[3].y = 0xBC;
    pt[3].x = t + 0xEC;
    p = *GADDR(GPTR(POLY_F4) *, 0x1F800000);
    x = 0xD0;
    y = 0xA0;
    ot = GADDR(void *, D_8012CF68 + 0xB64);
    SetPolyF4(p);
    SetSemiTrans(p, 1);
    SetShadeTex(p, 1);
    p->x0 = pt[0].x;
    p->y0 = pt[0].y;
    p->x1 = pt[1].x;
    p->y1 = pt[1].y;
    p->x2 = pt[3].x;
    p->y2 = pt[3].y;
    p->x3 = pt[2].x;
    p->y3 = pt[2].y;
    p->r0 = 0x40;
    p->g0 = 0;
    t = 0;
    p->b0 = t;
    t = GUEST(p + 1);
    AddPrim(ot, p);
    r = GADDR(void *, t);
    for (i = 0; i < 4; i++) {
        r = hud_add_line(ot, r, 0, pt[i].x, pt[i].y, pt[(i + 1) & 3].x, pt[(i + 1) & 3].y, 0xFF, 0, 0);
    }
    p = (POLY_F4 *)hud_add_sprite(ot, r, x, y, 0x38, 0x38, 0xC0, 0x40, 8);
    SetDrawMode((DR_MODE *)p, 0, 1, GetTPage(0, 0, 0x180, 0x100), D_80077128);
    q = (DR_MODE *)p + 1;
    AddPrim(ot, p);
    r = hud_add_sprite(ot, q, x, y - 6, 0x40, 8, 0, 0xE8, 8);
    r = hud_add_sprite(ot, r, x, y + 0x37, 0x40, 8, 0, 0xF0, 8);
    r = hud_add_sprite(ot, r, x - 0x24, y + 0x19, 0x28, 8, 0, 0xF8, 8);
    p = (POLY_F4 *)hud_add_sprite(ot, r, x + 0x38, y + 0x19, 0x18, 8, 0x28, 0xF8, 8);
    SetDrawMode((DR_MODE *)p, 0, 1, GetTPage(0, 0, 0x380, 0x100), D_80077128);
    q = (DR_MODE *)p + 1;
    AddPrim(ot, p);
    p = (POLY_F4 *)q;
    x = 0x30;
    y = 0xC8;
    for (n = 0, s = D_80059228[idx].name; *s; s++) {
        n++;
    }
    *GADDR(GPTR(void) *, 0x1F800000) = hud_add_tile(ot, p, x - 8, y - 4, (n + 2) * 8, 0x18, 0, 8, 0x20);
    sprintf(buf, D_80077180, D_80059334[idx][0]);
    hud_label(x, y, buf, 100);
    hud_label(x, y + 8, D_80059228[idx].name, 100);
    hud_label(x + 1, y + 1, buf, 0x11D);
    hud_label(x + 1, y + 9, D_80059228[idx].name, 0x11D);
}
