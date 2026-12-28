/* 0x80035638: Render (unused, no caller): a model renderer like the obj renderers (0x28-byte quad records, mirror flag +0x24, RDG_Nclip4, DpqColor, POLY_FT4 code 0x2C into the OT by depth, then the other record types: AddObjDQ3, gouraud RDG_NormalColorDpq*) */
/* From rr-decomp src/fn/func_80035638.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef union { s32 w; struct { s16 x, y; } v; } XY;
typedef struct { u8 _0[0x18]; s32 uv0; s32 uv1; u16 uv2; s16 z; u16 uv3; u16 _26; s16 rect[4]; } FaceT;
typedef struct { u8 b[4]; } B4;
typedef struct { u8 _0[0x18]; B4 col; s16 z; s16 _1e; } FaceF;
typedef struct { u8 _0[0x18]; u16 h18, h1a, h1c, h1e, h20; s16 z; u16 h24, _26; s16 rect[4]; } Face2;
typedef struct { u8 _0[0x30]; s32 uv0; s32 uv1; u16 uv2; s16 z; u16 uv3; u16 _3e; s16 rect[4]; } FaceGT;
typedef struct { u8 _0[0x34]; s16 z; s16 _36; } FaceG;
typedef struct { s16 n; s16 n2; s16 n3; s16 _6; s16 n4; s16 n5; GPTR(u8) faces; } Model;
typedef struct { u16 a; u16 b; GPTR(u8) ot; u8 _8[0x28 - 8]; u16 c0, c1, c2, c3; u8 _30[0x70 - 0x30]; u8 col[3]; u8 code; } Sub;
typedef struct {
    GPTR(u8) ot; u8 _4[4]; GPTR(Model) models; u8 _c[4];
    u8 col[4]; u8 _14[8]; s32 lim; s32 shift; s32 flip; s32 c28; s32 z; u8 _30[4];
    XY a, b, c, d; u8 _44[0x6C - 0x44];
    s32 sz0; u8 _70[0xC]; s32 sz1; u8 _80[0xC]; s32 sz2; u8 _90[0xC]; s32 sz3; u8 _a0[4];
    Sub sub;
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
s32 ADDPNclip4(void *, Ctx *, s32, s32, void *);
s32 RDG_Average4(void *, Ctx *); s32 RDG_NormalClip4(Ctx *);
void ReadSZfifo4(s32 *, s32 *, s32 *, s32 *);
u32 *psyq_80044098(u32 *, Sub *, s32, s32);
#define F2 ((Face2 *)(u8 *)f)
u32 *unused_obj_render_dq(u32 *q, Ctx *c, s32 idx, s32 uv, s32 a5, s32 a6) {
    Model *m = &c->models[idx];
    GPTR(u8) f = m->faces;
    Sub *s = &c->sub;
    u8 *ot;
    s32 i, z, d, l, r, z2;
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
    c->col[3] = 0x2C;
    for (i = 0; i < m->n2; i++, f += 0x30) {
        z = RDG_Average4(f, c);
        if (z == 0) continue;
        if (RDG_NormalClip4(c) == 0) continue;
        if (z < c->lim) {
            if (!(c->a.v.x <= 0x140 || c->b.v.x <= 0x140 || c->c.v.x <= 0x140 || c->d.v.x <= 0x140)) continue;
            if (!(c->a.v.y <= 0xF0 || c->b.v.y <= 0xF0 || c->c.v.y <= 0xF0 || c->d.v.y <= 0xF0)) continue;
            if (!(c->a.v.x >= 0 || c->b.v.x >= 0 || c->c.v.x >= 0 || c->d.v.x >= 0)) continue;
            if (!(c->a.v.y >= 0 || c->b.v.y >= 0 || c->c.v.y >= 0 || c->d.v.y >= 0)) continue;
            ReadSZfifo4(&c->sz0, &c->sz1, &c->sz2, &c->sz3);
            if (c->sz0 < 0x140 && c->sz1 < 0x140 && c->sz2 < 0x140 && c->sz3 < 0x140) continue;
        }
        d = z >> 10;
        l = a5 - d;
        if (l < 0) l = 0;
        r = a6 - d;
        if (r < 0) r = 0;
        z = z >> c->shift;
        if ((u32)(z - 1) < 0x1BF) {
            s->c0 = F2->h18;
            s->c1 = F2->h1c;
            s->c2 = F2->h20;
            s->c3 = F2->h24;
            s->ot = c->ot - ((z + F2->z) * 4 + 0x200);
            s->a = F2->h1a;
            s->b = F2->h1e;
            DpqColor(c->col, c->c28, s->col);
            SetDrawMode(q, 0, 1, 0, D_80077128);
            AddPrim(s->ot, PTR_POSTINC(DM, q));
            q = psyq_80044098(q, s, l, r);
            SetDrawMode(q, 0, 1, 0, F2->rect);
            AddPrim(s->ot, PTR_POSTINC(DM, q));
        }
    }
    for (i = 0; i < m->n3; i++, f += 0x20) {
        if (ADDPNclip4(q, c, idx, uv, f) > 0) {
            c->z = c->z >> c->shift;
            if ((u32)(c->z - 1) < 0x1BF) {
                *(s32 *)&((PF4 *)q)->a = c->a.w;
                *(s32 *)&((PF4 *)q)->b = c->b.w;
                *(s32 *)&((PF4 *)q)->c = c->c.w;
                *(s32 *)&((PF4 *)q)->d = c->d.w;
                DpqColor(&FF->col, c->c28, &((PF4 *)q)->r0);
                ((PF4 *)q)->tag = 0x05000000;
                AddPrim(c->ot - ((FF->z + c->z) * 4 + 0x200), PTR_POSTINC(PF4, q));
            }
        }
    }
    q = AddObjDQ3(q, c, idx, uv, m, &f);
    for (i = 0; i < m->n4; i++, f += 0x48) {
        if (RDG_Nclip4(f, c) > 0) {
            z2 = c->z >> c->shift;
            c->z = z2;
            if ((u32)(z2 - 1) < 0x1BF) {
                ot = c->ot - ((FGT->z + z2) * 4 + 0x200);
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
