/* 0x800267E4: Menu: the backdrop's moving waves: 112 points of two sine waves (phase from D_801D77A8), projected (RotTransPers3) as rows of polygons into the OT; (bright) chooses the colour code */
/* From rr-decomp src/fn/func_800267E4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct {            /* work area in the scratchpad (0x1F800060) */
    s32 p; s32 flag;
    SVECTOR v8, v10, v18, v20;
    DVECTOR s28, s2c, s30, s34;
} WaveWork;
typedef struct { s32 x, y; } WavePoint;
typedef struct {            /* POLY_G4 written as words */
    u32 tag;
    u32 c0; DVECTOR xy0; u32 uv0;
    u32 c1; DVECTOR xy1; u32 uv1;
    u32 c2; DVECTOR xy2; u32 uv2;
    u32 c3; DVECTOR xy3; u32 uv3;
} GT4;
extern u32 D_8012D020;      /* cheats (bit 2) */
extern s32 D_801D77A8;      /* the wave's phase */
extern u8 *D_8012CF68;      /* the frame buffer block (ordering table first) */
extern u32 D_1F800000;      /* the scratchpad's primitive cursor */
s32 rsin(s32 a);
s32 rcos(s32 a);
s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, DVECTOR *s0, DVECTOR *s1, DVECTOR *s2, s32 *p, s32 *flag);
void AddPrim(void *ot, void *p);

/* the title backdrop's waving sea: a 28 x 20 grid of gouraud quads, the heights a moving sine */
void backdrop_waves_draw(s32 a0) {
    WaveWork *sp = GADDR(WaveWork *, 0x1F800060);
    u32 *ot;
    s32 j;
    s32 prev;
    WavePoint *tbl;
    u32 code;
    s32 i, k, a, r, z, z0, w;
    s32 c0, c1, c2, c3;
    GT4 *prim;
    if (a0 || (D_8012D020 & 4)) code = 0x3E000000; else code = 0x3C000000;
    k = D_801D77A8;
    tbl = GADDR(WavePoint *, D_1F800000 + 0x71C0);     /* past this frame's primitives */
    for (i = 0; i < 0x70; i++) {
        r = rsin(k * 4) / 16 / 2 + 0x90;
        a = ((i * 2 % 28 << 12) - (k * 7 << 8)) / 28;
        tbl[i].x = rsin(a) * r / 256 / 64;
        tbl[i].y = rcos(a + 0x800) * r / 256 / 64 + 0x80;
    }
    prim = (GT4 *)(D_8012CF68 + 0xB70);
    ot = (u32 *)(D_8012CF68 + 0x96C);
    sp->v20.vy = tbl[0].x;
    sp->v20.vx = -0x230;
    sp->v20.vz = 0x190;
    prev = tbl[0].y;
    for (j = 1; j < 21; j++) {
        sp->v18 = sp->v20;
        c1 = prev;
        sp->v20.vy = tbl[j].x;
        sp->v20.vz -= 0x28;
        sp->v8 = sp->v18;
        sp->v10 = sp->v20;
        c3 = tbl[j].y;
        z0 = RotTransPers3(&sp->v18, &sp->v20, &sp->v20, &sp->s30, &sp->s34, &sp->s34, &sp->p, &sp->flag);
        prev = c3;
        for (i = 1; i < 29; i++, prim++) {
            sp->v8.vy = tbl[i + j - 1].x;
            sp->v8.vx += 0x28;
            c0 = c1;
            sp->v10.vy = tbl[i + j].x;
            sp->v10.vx += 0x28;
            c2 = c3;
            c1 = tbl[i + j - 1].y;
            c3 = tbl[i + j].y;
            sp->s28 = sp->s30;
            sp->s2c = sp->s34;
            w = z0;
            z0 = RotTransPers3(&sp->v8, &sp->v10, &sp->v10, &sp->s30, &sp->s34, &sp->s34, &sp->p, &sp->flag);
            z = (w + z0) >> 2;
            if ((u32)(z - 1) < 0x1BF) {
                prim->xy0 = sp->s28;
                prim->xy1 = sp->s2c;
                prim->xy2 = sp->s30;
                prim->xy3 = sp->s34;
                prim->c0 = (c0 << 16) | (c0 << 8) | c0 | code;
                prim->c1 = (c1 << 16) | (c1 << 8) | c1;
                prim->c2 = (c2 << 16) | (c2 << 8) | c2;
                prim->c3 = (c3 << 16) | (c3 << 8) | c3;
                AddPrim(ot - z, prim);
            }
        }
    }
    D_1F800000 = GUEST(prim) + 0x380;
}
