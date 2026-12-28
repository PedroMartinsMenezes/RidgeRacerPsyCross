/* 0x80033708: Render (unused): a textured quad split into 2^a x 2^b POLY_FT4 (vertices and UVs interpolated, RotTransPers3), pieces fully off screen skipped */
/* From rr-decomp src/fn/func_80033708.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { u8 r, g, b, cd; } CVECTOR;
typedef struct {
    u32 tag;
    CVECTOR c;
    DVECTOR xy0; u16 uv0, clut;
    DVECTOR xy1; u16 uv1, tpage;
    DVECTOR xy2; u16 uv2, pad2;
    DVECTOR xy3; u16 uv3, pad3;
} POLY_FT4;
typedef struct {            /* the subdivision's work area */
    u16 clut, tpage;
    s32 ot;                 /* the ordering table entry (a guest address, only passed on) */
    SVECTOR v0, v1, v2, v3; /* the quad's corners */
    u16 uv0, uv1, uv2, uv3;
    SVECTOR a, b, c, d;
    u16 ua, ub, uc, ud;
    u16 ue, uf;
    DVECTOR s0, s1, s2, s3;
    s32 w6C;
    CVECTOR col;
} Quad;
extern u8 D_80173152, D_80173153, D_80173154;   /* the far colour */
void AddPrim(s32 ot, void *p);
void SetFarColor(s32 r, s32 g, s32 b);
void psyq_8004136C(SVECTOR *a, SVECTOR *b, s32 t, SVECTOR *out);   /* vertex lerp */
void psyq_800413E8(u16 *a, u16 *b, s32 t, u16 *out);               /* UV lerp */
void RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, DVECTOR *s0, DVECTOR *s1, s32 *s2, s32 *p, s32 *flag);

/* a textured quad cut into 2^dx x 2^dy pieces, the ones off screen dropped */
POLY_FT4 *unused_poly_ft4_subdivide(POLY_FT4 *p, Quad *q, s32 dx, s32 dy)
{
    SVECTOR sv[2];
    SVECTOR unused[2];
    s32 i, j, nx, ny, t, clip;
    POLY_FT4 *r;

    q->b = q->v0;
    q->d = q->v2;
    q->ub = q->uv0;
    q->ud = q->uv2;
    nx = 1 << dx;
    ny = 1 << dy;
    for (i = 0; i < nx; i++) {
        t = (nx - i - 1) << (12 - dx);
        q->a = q->b;
        q->c = q->d;
        q->ua = q->ub;
        q->uc = q->ud;
        psyq_800413E8(&q->uv0, &q->uv1, t, &q->ub);
        psyq_800413E8(&q->uv2, &q->uv3, t, &q->ud);
        psyq_8004136C(&q->v0, &q->v1, t, &q->b);
        psyq_8004136C(&q->v2, &q->v3, t, &q->d);
        sv[0] = q->a;
        sv[1] = q->b;
        q->ue = q->ua;
        q->uf = q->ub;
        RotTransPers3(&sv[0], &sv[1], &sv[1], &q->s0, &q->s1, &q->w6C, &q->w6C, &q->w6C);
        for (j = 0, r = p; j < ny;) {
            t = (ny - j - 1) << (12 - dy);
            r->uv0 = q->ue;
            r->uv2 = q->uf;
            psyq_800413E8(&q->ua, &q->uc, t, &q->ue);
            psyq_800413E8(&q->ub, &q->ud, t, &q->uf);
            r->uv1 = q->ue;
            r->uv3 = q->uf;
            psyq_8004136C(&q->a, &q->c, t, &sv[0]);
            psyq_8004136C(&q->b, &q->d, t, &sv[1]);
            r->xy0 = q->s0;
            r->xy2 = q->s1;
            RotTransPers3(&sv[0], &sv[1], &sv[1], &q->s2, &q->s3, &q->w6C, &q->w6C, &q->w6C);
            clip = q->s0.vx > 320 && q->s1.vx > 320 && q->s2.vx > 320 && q->s3.vx > 320;
            if (q->s0.vx < 0 && q->s1.vx < 0 && q->s2.vx < 0 && q->s3.vx < 0) {
                clip = 1;
            }
            if (q->s0.vy > 240 && q->s1.vy > 240 && q->s2.vy > 240 && q->s3.vy > 240) {
                clip = 1;
            }
            if (q->s0.vy < 0 && q->s1.vy < 0 && q->s2.vy < 0 && q->s3.vy < 0) {
                clip = 1;
            }
            if (clip == 0) {
                r->xy1 = q->s2;
                r->xy3 = q->s3;
                r->clut = q->clut;
                r->tpage = q->tpage;
                p->tag = 0x09000000;
                r->c = q->col;
                AddPrim(q->ot, r++);
                p++;
            }
            j++;
            q->s0 = q->s2;
            q->s1 = q->s3;
        }
    }
    SetFarColor(D_80173152, D_80173153, D_80173154);
    return p;
}
