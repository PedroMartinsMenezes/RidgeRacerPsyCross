/* 0x80037238: Render: a model as flat semi-transparent quads (GP0 0x2B) in one colour: the cars' shadows */
/* From rr-decomp src/fn/func_80037238.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[4]; } Colour;
typedef struct { u8 _0[0x18]; Colour col; s16 z; s16 _1E; } Face;     /* 0x20 bytes */
typedef struct { u8 _0[4]; s16 n; s16 _6; u32 _8; GPTR(Face) faces; } Model;
typedef struct {            /* the renderers' work area (scratchpad 0x1F800038) */
    GPTR(u8)    ot;
    u8          _4[4];
    GPTR(Model) models;
    u8          _C[0x20 - 0xC];
    s32         shift;      /* +0x20: z >> shift = ordering table slot */
    s32         mirrored;   /* +0x24 */
    u8          _28[4];
    s32         z;          /* +0x2C */
    u8          _30[4];
    s32         a, b, c, d; /* +0x34: the projected SXY */
} Ctx;
typedef struct { u32 tag; u8 r0, g0, b0, code; s32 a, b, c, d; } Prim;  /* POLY_F4 */
s32  RDG_Nclip4(Face *f, Ctx *c);
void FlipRotMatrixX(void);
void FlipTRX(void);
void AddPrim(void *ot, void *p);

/* the model's faces as flat quads (a shadow: code 0x2B, semi-transparent) */
Prim *model_draw_shadow(Prim *q, Ctx *c, s32 idx) {
    Model *m = &c->models[idx];
    Face *f = m->faces;
    Prim *p = q;
    s32 i;
    if (c->mirrored) {
        FlipRotMatrixX();
        FlipTRX();
    }
    for (i = 0; i < m->n; i++, f++) {
        if (RDG_Nclip4(f, c) > 0) {
            c->z = c->z >> c->shift;
            if ((u32)(c->z - 1) < 0x1BF) {
                p->a = c->a;
                p->b = c->b;
                p->c = c->c;
                p->d = c->d;
                *(Colour *)&p->r0 = f->col;
                p->code = 0x2B;
                q->tag = 0x05000000;
                AddPrim(c->ot - ((f->z + c->z) * 4 + 0x200), p++);
                q++;
            }
        }
    }
    if (c->mirrored) {
        FlipRotMatrixX();
        FlipTRX();
    }
    return q;
}
