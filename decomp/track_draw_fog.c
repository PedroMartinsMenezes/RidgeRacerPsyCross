/* 0x80034050: Track: draws track polygon records (0x28 bytes) with depth cueing: ADDP_NormalClip4 culling, RDG_Average4, psyq_80044098 subdivision, DpqColor */
/* From rr-decomp src/fn/func_80034050.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
/* covers: track_draw */
/* track_draw_fog + track_draw dans le même fichier (ordre du module d'origine) : les deux MATCH.
   track_draw ne matche qu'après track_draw_fog (round-robin des registres de spill de reload, last_spill_reg, conservé d'une fonction à l'autre). */
#include "common.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    u8 p0[0x18];
    u16 u0, tp, u1, cb, u2;
    s16 zo;
    u16 u3, col;
} Face;
typedef struct { u8 p0[4]; GPTR(Face) f; u8 p1[6]; s16 n; u8 p2[0x20 - 0x10]; } Mdl;
typedef struct { u8 p0[8]; GPTR(Face) f; u8 p1[4]; s16 n; u8 p2[0x20 - 0x12]; } MdlB;
typedef struct { GPTR(MdlB) mdl; } X;
typedef struct { s32 x, y, z, id; } Obj;
typedef struct {
    u16 cb, tp; s32 ot;
    u8 p0[0x28 - 8];
    u16 uv0, uv1, uv2, uv3;
    u8 p1[0x70 - 0x30];
    s32 code;
} Prim;
typedef struct {
    s32 ot;
    GPTR(Mdl) mdl;
    u8 p0[0x10 - 8];
    u8 rgb[3];
    u8 code;
    u8 p1[0x1C - 0x14];
    s32 zmax, shift, flip, w28;
    u8 p2[0x34 - 0x2C];
    s16 sx0, sy0, sx1, sy1, sx2, sy2, sx3, sy3;
    MATRIX m;
    u8 p3[0x6C - 0x64];
    s32 z0; u8 q0[12];
    s32 z1; u8 q1[12];
    s32 z2; u8 q2[12];
    s32 z3; u8 q3[4];
    Prim prim;
} Ctx;
void FlipRotMatrixX(void);
void FlipTRX(void);
s32 RDG_Average4(Face *, Ctx *);
s32 ADDP_NormalClip4(s32, Ctx *, Obj *, s32);
void DpqColor(u8 *, s32, s32 *);
void ReadSZfifo4(s32 *, s32 *, s32 *, s32 *);
void SetTransMatrix(MATRIX *);
s32 psyq_80044098(s32, Prim *, s32, s32);

s32 RDG_NormalClip4(Ctx *);
s32 track_draw_fog(s32 ot, Ctx *c, Obj *obj, s32 n)
{
    s32 i;
    Mdl *m;
    s32 j, z, r, g, col, t;
    Face *f;
    MATRIX *mt;
    Prim *p;

    c->code = 0x2C;
    mt = &c->m;
    p = &c->prim;
    for (i = 0; i < n; i++, obj++) {
        if (obj->id < 0)
            continue;
        mt->t[0] = obj->x;
        mt->t[1] = obj->y;
        mt->t[2] = obj->z;
        SetTransMatrix(mt);
        m = &c->mdl[obj->id];
        if (c->flip) {
            FlipRotMatrixX();
            FlipTRX();
        }
        for (j = 0, f = m->f; j < m->n; j++, f++) {
            z = RDG_Average4(f, c);
            if (z == 0 || ADDP_NormalClip4(ot, c, obj, n) == 0)
                continue;
            col = f->col;
            r = col & 0xFF;
            g = (s16)col >> 8;
            if (z < c->zmax) {
                if (!(c->sx0 <= 320 || c->sx1 <= 320 || c->sx2 <= 320 || c->sx3 <= 320))
                    continue;
                if (!(c->sy0 <= 240 || c->sy1 <= 240 || c->sy2 <= 240 || c->sy3 <= 240))
                    continue;
                if (!(c->sx0 >= 0 || c->sx1 >= 0 || c->sx2 >= 0 || c->sx3 >= 0))
                    continue;
                if (!(c->sy0 >= 0 || c->sy1 >= 0 || c->sy2 >= 0 || c->sy3 >= 0))
                    continue;
                ReadSZfifo4(&c->z0, &c->z1, &c->z2, &c->z3);
                if (c->z0 < 320 && c->z1 < 320 && c->z2 < 320 && c->z3 < 320)
                    continue;
            }
            r -= z >> 10;
            g -= z >> 10;
            if (r < 0)
                r = 0;
            if (g < 0)
                g = 0;
            z >>= c->shift;
            if ((u32)(z - 1) < 0x1BF) {
                p->uv0 = f->u0;
                p->uv1 = f->u1;
                p->uv2 = f->u2;
                p->uv3 = f->u3;
                p->ot = c->ot - (t = (z + f->zo) * 4 + 0x200);
                p->cb = f->tp;
                p->tp = f->cb;
                DpqColor(c->rgb, c->w28, &p->code);
                ot = psyq_80044098(ot, p, r, g);
            }
        }
        if (c->flip) {
            FlipRotMatrixX();
            FlipTRX();
        }
    }
    return ot;
}

s32 track_draw(s32 ot, Ctx *c, Obj *obj, s32 n)
{
    s32 i;
    MdlB *m;
    s32 j, z, r, g, col, t;
    Face *f;
    MATRIX *mt;
    Prim *p;

    c->code = 0x2C;
    mt = &c->m;
    p = &c->prim;
    for (i = 0; i < n; i++, obj++) {
        if (obj->id < 0)
            continue;
        mt->t[0] = obj->x;
        mt->t[1] = obj->y;
        mt->t[2] = obj->z;
        SetTransMatrix(mt);
        m = &((MdlB *)(Mdl *)c->mdl)[obj->id];
        if (c->flip) {
            FlipRotMatrixX();
            FlipTRX();
        }
        for (j = 0, f = m->f; j < m->n; j++, f++) {
            z = RDG_Average4(f, c);
            if (z == 0 || RDG_NormalClip4(c) == 0)
                continue;
            col = f->col;
            r = col & 0xFF;
            g = (s16)col >> 8;
            if (z < c->zmax) {
                if (!(c->sx0 <= 320 || c->sx1 <= 320 || c->sx2 <= 320 || c->sx3 <= 320))
                    continue;
                if (!(c->sy0 <= 240 || c->sy1 <= 240 || c->sy2 <= 240 || c->sy3 <= 240))
                    continue;
                if (!(c->sx0 >= 0 || c->sx1 >= 0 || c->sx2 >= 0 || c->sx3 >= 0))
                    continue;
                if (!(c->sy0 >= 0 || c->sy1 >= 0 || c->sy2 >= 0 || c->sy3 >= 0))
                    continue;
                ReadSZfifo4(&c->z0, &c->z1, &c->z2, &c->z3);
                if (c->z0 < 320 && c->z1 < 320 && c->z2 < 320 && c->z3 < 320)
                    continue;
            }
            r -= z >> 10;
            g -= z >> 10;
            if (r < 0)
                r = 0;
            if (g < 0)
                g = 0;
            z >>= c->shift;
            if ((u32)(z - 1) < 0x1BF) {
                p->uv0 = f->u0;
                p->uv1 = f->u1;
                p->uv2 = f->u2;
                p->uv3 = f->u3;
                p->ot = c->ot - (t = (z + f->zo) * 4 + 0x200);
                p->cb = f->tp;
                p->tp = f->cb;
                p->code = 0x2D000000;
                ot = psyq_80044098(ot, p, r, g);
            }
        }
        if (c->flip) {
            FlipRotMatrixX();
            FlipTRX();
        }
    }
    return ot;
}
