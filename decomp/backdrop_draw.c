/* 0x800197A8: Menu: the backdrop panels: five 64-px sprite columns (hud_add_sprite; with (scroll) two more per column from the tables D_80072F88 / D_80072FA8), a blue gradient bar (POLY_G4, y 192..200), a dark tile below (y 200..240) and the draw mode */
/* From rr-decomp src/fn/func_800197A8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 r1, g1, b1, p1;
    s16 x1, y1; u8 r2, g2, b2, p2;
    s16 x2, y2; u8 r3, g3, b3, p3;
    s16 x3, y3;
} POLY_G4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, w, h; } TILE;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { u8 u, v; u8 pad[6]; } Tile64;
extern u32    *D_8012CF68;  /* the frame buffer block (ordering table first) */
extern void   *D_1F800000;  /* the scratchpad's primitive cursor */
extern s16     D_80072F88[];/* the sky tiles */
extern Tile64  D_80072FA8[];
extern s32     D_80077128[];
void *hud_add_sprite(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c);
u16   GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void  SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void  AddPrim(void *ot, void *p);
void  SetPolyG4(POLY_G4 *p);
void  SetTile(TILE *p);

/* the menus' backdrop: a row of sky sprites (three with mode), a gradient band and the ground */
void backdrop_draw(s32 mode)
{
    s32 tp;
    u32 *ot;
    void *p;
    Tile64 *e;
    s32 i, x, k;
    POLY_G4 *g;
    TILE *t;
    DR_MODE *d;
    ot = D_8012CF68 + 0x1C;
    tp = GetTPage(0, 0, 0x140, 0x100);
    p = D_1F800000;
    for (i = 0; i < 5; i++) {
        k = D_80072F88[(i + 1) & 0xF];
            e = &D_80072FA8[k];
        p = hud_add_sprite(ot, p, i * 64, 0x40, 0x40, 0x80, e->u, e->v, mode ? 0x62 : 0x63);
        if (mode) {
            k = D_80072F88[(i + 2) & 0xF];
            e = &D_80072FA8[k];
            p = hud_add_sprite(ot, p, i * 64, 0, 0x40, 0x20, e->u, e->v, 0x62);
            k = D_80072F88[(i + 4) & 0xF];
            e = &D_80072FA8[k];
            p = hud_add_sprite(ot, p, i * 64, 0x20, 0x40, 0x20, e->u, e->v, 0x62);
        }
    }
    g = (POLY_G4 *)p;
    SetPolyG4(g);
    g->x0 = 0; g->y0 = 0xC0;
    g->x1 = 0x140; g->y1 = 0xC0;
    g->x2 = 0; g->y2 = 0xC8;
    g->x3 = 0x140; g->y3 = 0xC8;
    g->r0 = 0x60; g->g0 = 0x80; g->b0 = 0xC0;
    g->r1 = 0x60; g->g1 = 0x80; g->b1 = 0xC0;
    g->r2 = 4; g->g2 = 10; g->b2 = 0x20;
    g->r3 = 4; g->g3 = 10; g->b3 = 0x20;
    AddPrim(ot, g);
    t = (TILE *)(g + 1);
    SetTile(t);
    t->x0 = 0; t->y0 = 0xC8; t->w = 0x140; t->h = 0x28;
    t->r0 = 0; t->g0 = 8; t->b0 = 0x20;
    AddPrim(ot, t);
    d = (DR_MODE *)(t + 1);
    SetDrawMode(d, 0, 1, tp, D_80077128);
    AddPrim(ot, d);
    D_1F800000 = d + 1;
}
