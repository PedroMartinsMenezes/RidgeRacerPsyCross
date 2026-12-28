/* 0x80018A9C: Render: the background panorama (textured quads in the deepest OT entry, DB + 0x70) turned with the camera heading, mirrored on the mirrored course; always right after world_objects_draw */
/* From rr-decomp src/fn/func_80018A9C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u16 uv0; u16 clut;
    s16 x1, y1; u16 uv1; u16 tpage;
    s16 x2, y2; u16 uv2; u16 pad1;
    s16 x3, y3; u16 uv3; u16 pad2;
} POLY_FT4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, w, h; } TILE;
typedef struct { u16 a, b, c, d; } UV4;
typedef struct { u8 _0[2]; u8 r, g, b, fog; u8 _6[0xC]; s16 clut; s16 mode; } Env;
extern Env D_80173150;
extern s32 D_801D9078, D_801D906C, D_801D907C, D_801D9080;
extern s32 D_8012D088;
extern s16 D_801733B8;
extern u8 *D_8012CF68;
extern u32 D_1F800000;
extern s16 D_80072F88[];
extern UV4 D_80072FA8[];
extern u8 D_80072F70[], D_80072F7C[];
extern u8 D_80072F74[][4], D_80072F80[][4];
s32 rsin(s32); s32 rcos(s32);
void SetPolyFT4(POLY_FT4 *);
void AddPrim(void *, void *);
#define CLUT(x) ((((x) / 16 + 0x1E0) << 6) + ((x) & 0xF))
/* the sky: up to 16 textured strips turned with the camera's roll, and the plain colour above
 * below them (by the course's fog colour) */
void sky_draw(void) {
    POLY_FT4 *p;
    s32 i;
    s32 dx;
    s32 dy;
    s32 ex;
    s32 ey;
    s32 base;
    TILE *t;
    UV4 *uv;
    s32 a, h, hx, hy, flip, r, s, c, X, Y, ymax, ymin, k, cl;
    s32 x0, x1, x2, x3, y0, y1, y2, y3;
    u8 *col;
    s32 v;
    p = GADDR(POLY_FT4 *, D_1F800000);
    a = D_801D9078 & 0xFFF;
    if (a >= 0x800) a -= 0x1000;
    h = a + 2;
    a = h + D_801D906C / 16;
    if (a < -0x200) {
        ymax = 0xEF;
        ymin = 0xF0;
    } else if (a > 0x200) {
        ymax = -1;
        ymin = 0;
    } else {
        flip = D_8012D088;
        h = D_801D907C;
        if (flip) h = -h;
        h = (h + 0x200) & 0xFFF;
        a /= 2;
        base = h >> 7;
        h >>= 1;
        h &= 0x3F;
        hy = (-0x100 - h) << 8;
        hx = (-0x80 - a) << 8;
        r = D_801D9080;
        if (!flip) r = -r;
        s = rsin(r);
        c = rcos(r);
        X = (c * hy + s * hx) / 4096 + 0xA000;
        Y = (-s * hy + c * hx) / 4096 + 0x7800;
        dx = c * 4;
        dy = -s * 4;
        ex = s * 8;
        ey = c * 8;
        ymax = Y / 256;
        ymin = (Y + ey) / 256;
        for (i = 0; i < 8; i++, X += dx, Y += dy) {
            x0 = X / 256;
            x1 = (X + dx) / 256;
            x2 = (X + ex) / 256;
            x3 = (X + dx + ex) / 256;
            if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0) goto next;
            if (x0 >= 0x140 && x1 >= 0x140 && x2 >= 0x140 && x3 >= 0x140) goto next;
            y0 = Y / 256;
            y1 = (Y + dy) / 256;
            y2 = (Y + ey) / 256;
            y3 = (Y + dy + ey) / 256;
            if (ymax < y0) ymax = y0;
            if (ymax < y1) ymax = y1;
            if (y2 < ymin) ymin = y2;
            if (y3 < ymin) ymin = y3;
            k = D_80072F88[(base + i + 3) & 0xF];
            uv = &D_80072FA8[k];
            SetPolyFT4(p);
            p->x0 = x0;
            p->x1 = x1; p->x2 = x2; p->x3 = x3;
            p->y0 = y0; p->y1 = y1; p->y2 = y2; p->y3 = y3;
            p->uv0 = uv->a; p->uv1 = uv->b; p->uv2 = uv->c; p->uv3 = uv->d;
            if (D_80173150.mode) {
                p->r0 = p->g0 = p->b0 = D_80173150.fog;
            } else {
                p->r0 = D_80173150.r; p->g0 = D_80173150.g; p->b0 = D_80173150.b;
            }
            p->tpage = k < 8 ? 0x15 : 0x16;
            cl = D_801733B8 ? CLUT(D_80173150.clut == 0x62 ? 0x49 : D_80173150.clut) : CLUT(D_80173150.clut);
            p->clut = cl;
            AddPrim(D_8012CF68 + 0x70, p++);
            x0 = X / 256;
            x1 = (X + dx) / 256;
            x2 = (X - ex) / 256;
            x3 = (X + dx - ex) / 256;
            if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0) goto next;
            if (x0 >= 0x140 && x1 >= 0x140 && x2 >= 0x140 && x3 >= 0x140) goto next;
            y0 = Y / 256;
            y1 = (Y + dy) / 256;
            y2 = (Y - ey) / 256;
            y3 = (Y + dy - ey) / 256;
            if (ymax < y2) ymax = y2;
            if (ymax < y3) ymax = y3;
            if (y0 < ymin) ymin = y0;
            if (y1 < ymin) ymin = y1;
            k = D_80072F88[(base + i) & 0xF];
            uv = &D_80072FA8[k];
            SetPolyFT4(p);
            p->x0 = x0;
            p->x1 = x1; p->x2 = x2; p->x3 = x3;
            p->y0 = y0; p->y1 = y1; p->y2 = y2; p->y3 = y3;
            p->uv0 = uv->a; p->uv1 = uv->b;
            if (D_80173150.mode) {
                p->uv2 = uv->c; p->uv3 = uv->d;
            } else {
                p->uv2 = uv->a; p->uv3 = uv->b;
            }
            if (D_80173150.mode) {
                p->r0 = p->g0 = p->b0 = D_80173150.fog;
            } else {
                p->r0 = D_80173150.r; p->g0 = D_80173150.g; p->b0 = D_80173150.b;
            }
            p->tpage = k < 8 ? 0x15 : 0x16;
            cl = D_801733B8 ? CLUT(D_80173150.clut == 0x62 ? 0x49 : D_80173150.clut) : CLUT(D_80173150.clut);
            p->clut = cl;
            AddPrim(D_8012CF68 + 0x70, p++);
        next:;
        }
    }
    t = (TILE *)p;
    if (ymax >= 0) {
        t->tag = 0x03000000;
        t->y0 = 0;
        t->x0 = 0;
        t->w = 0x140;
        t->h = ymax + 1;
        if (D_80173150.mode) {
            col = D_801733B8 ? D_80072F74[1] : D_80072F74[0];
            v = col[0] * D_80173150.fog / 128; t->r0 = v > 255 ? 255 : v;
            v = col[1] * D_80173150.fog / 128; t->g0 = v > 255 ? 255 : v;
            v = col[2] * D_80173150.fog / 128; t->b0 = v > 255 ? 255 : v;
        } else {
            v = D_80072F70[0] * D_80173150.r / 128; t->r0 = v > 255 ? 255 : v;
            v = D_80072F70[1] * D_80173150.g / 128; t->g0 = v > 255 ? 255 : v;
            v = D_80072F70[2] * D_80173150.b / 128; t->b0 = v > 255 ? 255 : v;
        }
        t->code = 0x60;
        AddPrim(D_8012CF68 + 0x70, t++);
    }
    if (ymin < 0xF0) {
        t->tag = 0x03000000;
        t->x0 = 0;
        t->y0 = ymin;
        t->w = 0x140;
        t->h = 0xF0 - ymax;
        if (D_80173150.mode) {
            col = D_801733B8 ? D_80072F80[1] : D_80072F80[0];
            v = col[0] * D_80173150.fog / 128; t->r0 = v > 255 ? 255 : v;
            v = col[1] * D_80173150.fog / 128; t->g0 = v > 255 ? 255 : v;
            v = col[2] * D_80173150.fog / 128; t->b0 = v > 255 ? 255 : v;
        } else {
            v = D_80072F7C[0] * D_80173150.r / 128; t->r0 = v > 255 ? 255 : v;
            v = D_80072F7C[1] * D_80173150.g / 128; t->g0 = v > 255 ? 255 : v;
            v = D_80072F7C[2] * D_80173150.b / 128; t->b0 = v > 255 ? 255 : v;
        }
        t->code = 0x60;
        AddPrim(D_8012CF68 + 0x70, t++);
    }
    D_1F800000 = GUEST(t);
}
