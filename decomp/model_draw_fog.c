/* 0x80034EFC: Render: an OBJ.RRO model with depth cueing (DpqColor, AddObjDQ3, RDG_NormalColorDpq*) */
/* From rr-decomp src/fn/func_80034EFC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef union { s32 w; struct { s16 x, y; } v; } XY;
typedef struct { u8 _0[0x18]; s32 uv0; s32 uv1; u16 uv2; s16 z; u16 uv3; u16 _26; s16 rect[4]; } FaceT;
typedef struct { u8 _0[0x18]; u8 col[4]; s16 z; s16 _1e; } FaceF;
typedef struct { u8 _0[0x30]; s32 uv0; s32 uv1; u16 uv2; s16 z; u16 uv3; u16 _3e; s16 rect[4]; } FaceGT;
typedef struct { u8 _0[0x34]; s16 z; s16 _36; } FaceG;
typedef struct { s16 n; s16 n2; s16 n3; s16 _6; s16 n4; s16 n5; GPTR(u8) faces; } Model;
typedef struct {
    GPTR(u8) ot; u8 _4[4]; GPTR(Model) models; u8 _c[4];
    u8 col[4]; u8 _14[8]; s32 lim; s32 shift; s32 flip; s32 c28; s32 z; u8 _30[4];
    XY a, b, c, d;
} Ctx;
typedef struct { u32 tag; u8 r0, g0, b0, code; XY a; s32 uv0; XY b; s32 uv1; XY c; u16 uv2; u16 _1e; XY d; u16 uv3; u16 _26; } PFT4;
typedef struct { u32 tag; u8 r0, g0, b0, code; XY a, b, c, d; } PF4;
typedef struct { u32 tag; u8 r0, g0, b0, code; XY a; s32 uv0; u32 c1; XY b; s32 uv1; u32 c2; XY c; u16 uv2; u16 _26; u32 c3; XY d; u16 uv3; u16 _32; } PGT4;
typedef struct { u32 tag; u8 r0, g0, b0, code; XY a; u32 c1; XY b; u32 c2; XY c; u32 c3; XY d; } PG4;
typedef struct { u32 w[3]; } DM;
s32 RDG_Nclip4(void *, Ctx *);
void RDG_NormalColorDpqGT4(void *, Ctx *, void *);
void RDG_NormalColorDpqG4(void *, Ctx *, void *);
void FlipRotMatrixX(void); void FlipTRX(void); void AddPrim(void *, void *);
void DpqColor(void *, s32, void *);
u32 *AddObjDQ3(u32 *q, Ctx *c, s32 idx, s32 uv, Model *m, void *f);   /* f: a GPTR(u8), advanced */
void SetDrawMode(void *, s32, s32, s32, void *);
extern s16 D_80077128[];
#define FT ((FaceT *)(u8 *)f)
#define FF ((FaceF *)(u8 *)f)
#define FGT ((FaceGT *)(u8 *)f)
#define FG ((FaceG *)(u8 *)f)
u32 *model_draw_fog(u32 *q, Ctx *c, s32 idx, s32 uv) {
    Model *m = &c->models[idx];
    GPTR(u8) f = m->faces;
    u8 *ot;
    s32 i, z;
    if (c->flip) {
        FlipRotMatrixX();
        FlipTRX();
    }
    for (i = 0; i < m->n; i++, f += 0x28) {
        if (RDG_Nclip4(f, c) > 0) {
            c->z = c->z >> c->shift;
            if ((u32)(c->z - 1) < 0x1BF) {
                *(s32 *)&((PFT4 *)q)->a = c->a.w;
                *(s32 *)&((PFT4 *)q)->b = c->b.w;
                *(s32 *)&((PFT4 *)q)->c = c->c.w;
                *(s32 *)&((PFT4 *)q)->d = c->d.w;
                ((PFT4 *)q)->uv0 = uv + FT->uv0;
                ((PFT4 *)q)->uv1 = FT->uv1;
                ((PFT4 *)q)->uv2 = FT->uv2;
                ((PFT4 *)q)->uv3 = FT->uv3;
                DpqColor(c->col, c->c28, &((PFT4 *)q)->r0);
                ((PFT4 *)q)->tag = 0x09000000;
                ((PFT4 *)q)->code = 0x2C;
                AddPrim(c->ot - ((FT->z + c->z) * 4 + 0x200), PTR_POSTINC(PFT4, q));
            }
        }
    }
    for (i = 0; i < m->n2; i++, f += 0x30) {
        if (RDG_Nclip4(f, c) > 0) {
            z = c->z >> c->shift;
            c->z = z;
            if ((u32)(z - 1) < 0x1BF) {
                ot = c->ot - ((FT->z + z) * 4 + 0x200);
                SetDrawMode(q, 0, 1, 0, D_80077128);
                AddPrim(ot, PTR_POSTINC(DM, q));

                *(s32 *)&((PFT4 *)q)->a = c->a.w;
                *(s32 *)&((PFT4 *)q)->b = c->b.w;
                *(s32 *)&((PFT4 *)q)->c = c->c.w;
                *(s32 *)&((PFT4 *)q)->d = c->d.w;
                ((PFT4 *)q)->uv0 = uv + FT->uv0;
                ((PFT4 *)q)->uv1 = FT->uv1;
                ((PFT4 *)q)->uv2 = FT->uv2;
                ((PFT4 *)q)->uv3 = FT->uv3;
                DpqColor(c->col, c->c28, &((PFT4 *)q)->r0);
                ((PFT4 *)q)->tag = 0x09000000;
                ((PFT4 *)q)->code = 0x2C;
                AddPrim(ot, PTR_POSTINC(PFT4, q));
                SetDrawMode(q, 0, 1, 0, FT->rect);
                AddPrim(ot, PTR_POSTINC(DM, q));

            }
        }
    }
    for (i = 0; i < m->n3; i++, f += 0x20) {
        if (RDG_Nclip4(f, c) > 0) {
            c->z = c->z >> c->shift;
            if ((u32)(c->z - 1) < 0x1BF) {
                *(s32 *)&((PF4 *)q)->a = c->a.w;
                *(s32 *)&((PF4 *)q)->b = c->b.w;
                *(s32 *)&((PF4 *)q)->c = c->c.w;
                *(s32 *)&((PF4 *)q)->d = c->d.w;
                DpqColor(FF->col, c->c28, &((PF4 *)q)->r0);
                ((PF4 *)q)->tag = 0x05000000;
                AddPrim(c->ot - ((FF->z + c->z) * 4 + 0x200), PTR_POSTINC(PF4, q));
            }
        }
    }
    q = AddObjDQ3(q, c, idx, uv, m, &f);
    for (i = 0; i < m->n4; i++, f += 0x48) {
        if (RDG_Nclip4(f, c) > 0) {
            z = c->z >> c->shift;
            c->z = z;
            if ((u32)(z - 1) < 0x1BF) {
                ot = c->ot - ((FGT->z + z) * 4 + 0x200);
                SetDrawMode(q, 0, 1, 0, D_80077128);
                AddPrim(ot, PTR_POSTINC(DM, q));

                *(s32 *)&((PGT4 *)q)->a = c->a.w;
                *(s32 *)&((PGT4 *)q)->b = c->b.w;
                *(s32 *)&((PGT4 *)q)->c = c->c.w;
                *(s32 *)&((PGT4 *)q)->d = c->d.w;
                ((PGT4 *)q)->uv0 = uv + FGT->uv0;
                ((PGT4 *)q)->uv1 = FGT->uv1;
                ((PGT4 *)q)->uv2 = FGT->uv2;
                ((PGT4 *)q)->uv3 = FGT->uv3;
                RDG_NormalColorDpqGT4(q, c, f);
                ((PGT4 *)q)->tag = 0x0C000000;
                ((PGT4 *)q)->code = 0x3C;
                AddPrim(ot, PTR_POSTINC(PGT4, q));
                SetDrawMode(q, 0, 1, 0, FGT->rect);
                AddPrim(ot, PTR_POSTINC(DM, q));

            }
        }
    }
    for (i = 0; i < m->n5; i++, f += 0x38) {
        if (RDG_Nclip4(f, c) > 0) {
            c->z = c->z >> c->shift;
            if ((u32)(c->z - 1) < 0x1BF) {
                *(s32 *)&((PG4 *)q)->a = c->a.w;
                *(s32 *)&((PG4 *)q)->b = c->b.w;
                *(s32 *)&((PG4 *)q)->c = c->c.w;
                *(s32 *)&((PG4 *)q)->d = c->d.w;
                RDG_NormalColorDpqG4(q, c, f);
                ((PG4 *)q)->tag = 0x08000000;
                AddPrim(c->ot - ((FG->z + c->z) * 4 + 0x200), PTR_POSTINC(PG4, q));
            }
        }
    }
    if (c->flip) {
        FlipRotMatrixX();
        FlipTRX();
    }
    return q;
}
