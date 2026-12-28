/* 0x80036D30: Render (unused, no caller): a variant of unused_obj_render_dq (fewer record types) */
/* From rr-decomp src/fn/func_80036D30.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef union { s32 w; struct { s16 x, y; } v; } XY;
typedef struct { u8 _0[0x18]; s32 uv0; s32 uv1; u16 uv2; s16 z; u16 uv3; u16 _26; } Face;      /* 0x28 */
typedef struct { u8 _0[0x18]; u16 h18, h1a, h1c, h1e, h20; s16 z; u16 h24, _26; s16 rect[4]; } Face2;   /* 0x30 */
typedef struct { s16 n; s16 n2; u32 _4; u32 _8; GPTR(Face) faces; } Model;
typedef struct {            /* psyq_80044098's subdivision work area */
    u16 a; u16 b;
    GPTR(u8) ot;
    u8  _8[0x28 - 8];
    u16 c0, c1, c2, c3;
    u8  _30[0x70 - 0x30];
    u8  col[4];
} Sub;
typedef struct {            /* the renderers' work area (scratchpad 0x1F800038) */
    GPTR(u8) ot;
    u8 _4[4];
    GPTR(Model) models;
    u8 _c[4];
    u8 col[3]; u8 code; u8 _14[8];
    s32 lim; s32 shift; s32 mirrored; s32 c28; s32 z; u8 _30[4];
    XY a, b, c, d; u8 _44[0x6C - 0x44];
    s32 sz0; u8 _70[0xC]; s32 sz1; u8 _80[0xC]; s32 sz2; u8 _90[0xC]; s32 sz3; u8 _a0[4];
    Sub sub;
} Ctx;
typedef struct { u32 tag; u8 r0, g0, b0, code; XY a; s32 uv0; XY b; s32 uv1; XY c; u16 uv2; u16 _1e; XY d; u16 uv3; u16 _26; } Prim;
typedef struct { u32 w[3]; } DM;
s32  RDG_Nclip4(Face *f, Ctx *c);
s32  RDG_Average4(Face2 *f, Ctx *c);
s32  RDG_NormalClip4(Ctx *c);
void FlipRotMatrixX(void);
void FlipTRX(void);
void AddPrim(void *ot, void *p);
void ReadSZfifo4(s32 *z0, s32 *z1, s32 *z2, s32 *z3);
void DpqColor(void *in, s32 p, void *out);
Prim *psyq_80044098(Prim *p, Sub *s, s32 l, s32 r);
void SetDrawMode(void *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
extern s16 D_80077128[];
#define G ((Face2 *)f)

/* a model with depth cueing: its quads, then its subdivided quads (the near ones cut finer) */
Prim *unused_obj_render_dq2(Prim *q, Ctx *c, s32 idx, s32 uv, s32 a5, s32 a6) {
    Model *m = &c->models[idx];
    Face *f = m->faces;
    Sub *s = &c->sub;
    Prim *p;
    DM *dm;
    s32 i, z, d, l, r;
    if (c->mirrored) {
        FlipRotMatrixX();
        FlipTRX();
    }
    p = q;
    for (i = 0; i < m->n; i++, f++) {
        if (RDG_Nclip4(f, c) > 0) {
            c->z = c->z >> c->shift;
            if ((u32)(c->z - 1) < 0x1BF) {
                p->a.w = c->a.w;
                p->b.w = c->b.w;
                p->c.w = c->c.w;
                p->d.w = c->d.w;
                p->uv0 = uv + f->uv0;
                p->uv1 = f->uv1;
                p->uv2 = f->uv2;
                p->uv3 = f->uv3;
                DpqColor(c->col, c->c28, &q->r0);
                q->tag = 0x09000000;
                p->code = 0x2C;
                AddPrim(c->ot - ((f->z + c->z) * 4 + 0x200), p++);
                q++;
            }
        }
    }
    c->code = 0x2C;
    for (i = 0; i < m->n2; i++, f = (Face *)((Face2 *)f + 1)) {
        z = RDG_Average4(G, c);
        if (z == 0) continue;
        if (RDG_NormalClip4(c) == 0) continue;
        if (z < c->lim) {           /* near: on screen, and not all in front of the near plane */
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
            s->c0 = G->h18;
            s->c1 = G->h1c;
            s->c2 = G->h20;
            s->c3 = G->h24;
            s->ot = c->ot - ((z + G->z) * 4 + 0x200);
            s->a = G->h1a;
            s->b = G->h1e;
            DpqColor(c->col, c->c28, s->col);
            SetDrawMode(q, 0, 1, 0, D_80077128);
            dm = (DM *)q;
            q = (Prim *)(dm + 1);
            AddPrim(s->ot, dm);
            q = psyq_80044098(q, s, l, r);
            SetDrawMode(q, 0, 1, 0, G->rect);
            dm = (DM *)q;
            q = (Prim *)(dm + 1);
            AddPrim(s->ot, dm);
        }
    }
    if (c->mirrored) {
        FlipRotMatrixX();
        FlipTRX();
    }
    return q;
}
