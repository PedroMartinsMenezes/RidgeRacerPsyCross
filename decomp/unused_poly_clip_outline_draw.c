/* 0x8001272C: Render (unused, no caller): clips a polygon (psyq_800414B0 into 0x1F800060) and draws its outline as LINE_F2 at the average depth, colour by its facing (D_80077130 / +4) */
/* From rr-decomp src/fn/func_8001272C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u16 x, y; } DV;    /* DVECTOR passed by value: built with lhu/sll/or */
typedef struct { u8 pad[0x10]; s32 z; s32 pad2; u16 sx, sy; } ClipVertex;
typedef struct { u32 tag; s32 rgbc; s16 x0, y0, x1, y1; } LINE_F2;
typedef struct { s16 v[3]; } SV;
typedef struct { SV a, b, c, d; s16 pad[5]; s16 dz; } Quad;
extern s32 D_80077130[];    /* the two outline colours (front, back) */
void SetGeomOffset(s32 x, s32 y);
s32  psyq_800414B0(SV *a, SV *b, SV *c, SV *d, void *out);   /* clips a quad: out gets the vertices */
s32  NormalClip(DV a, DV b, DV c);
void AddPrim(void *ot, void *p);
typedef struct { GPTR(LINE_F2) prim; } ScratchPrim;     /* 0x1F800000: the primitive cursor */
typedef struct { GPTR(u32) ot; } ScratchOt;             /* 0x1F800004: the ordering table */
#define SCR ((ScratchPrim *)GADDR(ScratchPrim *, 0x1F800000))
#define PRIM (SCR->prim)

/* a quad clipped to the view and drawn as its outline (debug) */
void unused_poly_clip_outline_draw(Quad *q)
{
    GPTR(ClipVertex) *list = GADDR(GPTR(ClipVertex) *, 0x1F800060);
    s32 n, i, j, z, c;
    s32 *cp;
    SetGeomOffset(0, 0);
    n = psyq_800414B0(&q->a, &q->c, &q->b, &q->d, list);
    SetGeomOffset(160, 120);
    if (n >= 3) {
        z = 0;
        for (i = 0; i < n; i++) {
            ClipVertex *t = list[i];
            t->sx += 160;
            z += t->z;
            list[i]->sy += 120;
        }
        z = z / 4 / n;
        z >>= 5;
        if (z < 0x1C0) if (z > 0) {
            z += q->dz + 0x80;
            if (z > 0) {
                j = NormalClip(*(DV *)&list[0]->sx, *(DV *)&list[1]->sx, *(DV *)&list[2]->sx);
                cp = D_80077130;
                if (j > 0) {
                    cp++;
                }
                c = *cp;
                for (i = 0; i < n; i = j) {
                    ClipVertex *a, *b;
                    j = i + 1;
                    a = list[i];
                    b = list[j % n];
                    PRIM->x0 = a->sx;
                    PRIM->y0 = a->sy;
                    PRIM->x1 = b->sx;
                    PRIM->y1 = b->sy;
                    PRIM->rgbc = c;
                    PRIM->tag = 0x3000000;
                    AddPrim(GADDR(ScratchOt *, 0x1F800004)->ot - z, PRIM++);
                }
            }
        }
    }
}
