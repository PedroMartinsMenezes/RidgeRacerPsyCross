/* 0x80033BFC: Render (unused): unused_poly_ft4_subdivide mirrored (x = 320 - x), no off-screen skip */
/* From rr-decomp src/fn/func_80033BFC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef u16 UV;
typedef struct { s16 x, y; } DXY;
typedef struct { u8 r, g, b, c; } CV;
typedef struct {            /* the subdivision's work area */
    u16 clut, tpage;
    GPTR(u32) ot;
    SVECTOR v08, v10, v18, v20;     /* the quad's corners */
    UV uv28, uv2A, uv2C, uv2E;
    SVECTOR v30, v38, v40, v48;
    UV uv50, uv52, uv54, uv56, uv58, uv5A;
    DXY xy5C, xy60;
    s32 pad64[2];
    s32 x6C;
    CV col;
} Work;
typedef struct {
    u32 tag;
    CV col;
    s16 x0, y0; UV uv0; u16 clut;
    s16 x1, y1; UV uv1; u16 tpage;
    s16 x2, y2; UV uv2; u16 pad1;
    s16 x3, y3; UV uv3; u16 pad2;
} POLY_FT4;
extern u8 D_80173152, D_80173153, D_80173154;   /* the far colour */
void psyq_800413E8(UV *a, UV *b, s32 t, UV *out);              /* UV lerp */
void psyq_8004136C(SVECTOR *a, SVECTOR *b, s32 t, SVECTOR *out);/* vertex lerp */
void RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, DXY *s0, DXY *s1, s32 *s2, s32 *p, s32 *flag);
void AddPrim(void *ot, void *p);
void SetFarColor(s32 r, s32 g, s32 b);

/* a textured quad cut into 2^sx x 2^sy pieces, x mirrored (320 - x) */
POLY_FT4 *unused_poly_ft4_subdivide_mirror(POLY_FT4 *prim, Work *w, s32 sx, s32 sy)
{
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    POLY_FT4 *p;
    s32 n, m, i, j, s;
    w->v38 = w->v08;
    w->v48 = w->v18;
    w->uv52 = w->uv28;
    w->uv56 = w->uv2C;
    n = 1 << sx;
    m = 1 << sy;
    for (i = 0; i < n; i++) {
        s = (n - i - 1) << (12 - sx);
        w->v30 = w->v38;
        w->v40 = w->v48;
        w->uv50 = w->uv52;
        w->uv54 = w->uv56;
        psyq_800413E8(&w->uv28, &w->uv2A, s, &w->uv52);
        psyq_800413E8(&w->uv2C, &w->uv2E, s, &w->uv56);
        psyq_8004136C(&w->v08, &w->v10, s, &w->v38);
        psyq_8004136C(&w->v18, &w->v20, s, &w->v48);
        a = w->v30;
        b = w->v38;
        w->uv58 = w->uv50;
        w->uv5A = w->uv52;
        RotTransPers3(&a, &b, &b, &w->xy5C, &w->xy60, &w->x6C, &w->x6C, &w->x6C);
        for (j = 0, p = prim; j < m; j++, prim++) {
            s = (m - j - 1) << (12 - sy);
            p->uv0 = w->uv58;
            p->uv2 = w->uv5A;
            psyq_800413E8(&w->uv50, &w->uv54, s, &w->uv58);
            psyq_800413E8(&w->uv52, &w->uv56, s, &w->uv5A);
            p->uv1 = w->uv58;
            p->uv3 = w->uv5A;
            psyq_8004136C(&w->v30, &w->v40, s, &a);
            psyq_8004136C(&w->v38, &w->v48, s, &b);
            p->x0 = 0x140 - w->xy5C.x;
            p->y0 = w->xy5C.y;
            p->x2 = 0x140 - w->xy60.x;
            p->y2 = w->xy60.y;
            RotTransPers3(&a, &b, &b, &w->xy5C, &w->xy60, &w->x6C, &w->x6C, &w->x6C);
            p->x1 = 0x140 - w->xy5C.x;
            p->y1 = w->xy5C.y;
            p->x3 = 0x140 - w->xy60.x;
            p->y3 = w->xy60.y;
            p->clut = w->clut;
            p->tpage = w->tpage;
            prim->tag = 0x09000000;
            p->col = w->col;
            AddPrim(w->ot, p++);
        }
    }
    SetFarColor(D_80173152, D_80173153, D_80173154);
    return prim;
}
