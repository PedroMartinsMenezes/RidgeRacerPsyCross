/* 0x80019A78: Menu: the name entry screen's 2D: five 64x128 sprites across the top (D_80072F88 / D_80072FA8), a blue gradient band (POLY_G4 y 128..136) and a dark TILE below */
/* From rr-decomp src/fn/func_80019A78.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 r1, g1, b1, p1;
    s16 x1, y1; u8 r2, g2, b2, p2;
    s16 x2, y2; u8 r3, g3, b3, p3;
    s16 x3, y3;
} POLY_G4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 w, h; } TILE;
typedef struct { u8 u, v; u8 _2[6]; } Tile64;
extern s16    D_80072F88[];     /* the five sky tiles */
extern Tile64 D_80072FA8[];
void SetPolyG4(POLY_G4 *p);
void SetTile(TILE *p);

#define SCRATCH_CURSOR  (*GADDR(GPTR(POLY_G4) *, 0x1F800000))   /* next free primitive */

/* the initials screen's backdrop: 5 sky sprites, a gradient band, the dark ground */
void name_entry_backdrop_draw(void) {
    u_long *ot = &DB->ot[0x1C];
    s32 tp = GetTPage(0, 0, 0x140, 0x100);
    s32 i = 0;
    s16 *tb = D_80072F88;
    POLY_G4 *g = SCRATCH_CURSOR;
    TILE *t;
    DR_MODE *dm;
    for (; i < 5; i++) {
        Tile64 *e = &D_80072FA8[tb[i & 15]];
        g = (POLY_G4 *)hud_add_sprite(ot, g, i * 64, 0, 0x40, 0x80, e->u, e->v, 0x63);
    }
    SetPolyG4(g);
    g->x0 = 0;
    g->y0 = 0x80;
    g->x1 = 0x140;
    g->y1 = 0x80;
    g->x2 = 0;
    g->y2 = 0x88;
    g->x3 = 0x140;
    g->y3 = 0x88;
    g->r0 = 0x60;
    g->g0 = 0x80;
    g->b0 = 0xC0;
    g->r1 = 0x60;
    g->g1 = 0x80;
    g->b1 = 0xC0;
    g->r2 = 4;
    g->g2 = 10;
    g->b2 = 0x20;
    g->r3 = 4;
    g->g3 = 10;
    g->b3 = 0x20;
    AddPrim(ot, g);
    t = (TILE *)(g + 1);
    SetTile(t);
    t->x0 = 0;
    t->y0 = 0x88;
    t->w = 0x140;
    t->h = 0x68;
    t->r0 = 0;
    t->g0 = 8;
    t->b0 = 0x20;
    AddPrim(ot, t);
    dm = (DR_MODE *)(t + 1);
    SetDrawMode(dm, 0, 1, tp, &D_80077128);
    AddPrim(ot, dm);
    *GADDR(GPTR(DR_MODE) *, 0x1F800000) = dm + 1;
}
