/* 0x800266B8: Menu: (buffer) the backdrop waves' polygons in that drawing buffer: 20 rows x 28 POLY_GT4 (0x34 bytes each, from D_8012E4C0 + buffer * 0x22BF4) with the texture page (704, 256) and CLUT 0x7E8C; backdrop_waves_draw fills in their positions each frame */
/* From rr-decomp src/fn/func_800266B8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 pad2; u8 r3, g3, b3, p3; s16 x3, y3; u8 u3, v3; u16 pad3; } POLY_GT4;
typedef struct { POLY_GT4 p[20][28]; u8 rest[0x22BF4 - 560 * 0x34]; } Bg;
extern Bg D_8012E4C0[];
u16 GetTPage(s32, s32, s32, s32); void SetPolyGT4(POLY_GT4 *);
void backdrop_waves_prims_init(s32 b) {
    s32 i, j;
    u16 tp = GetTPage(0, 0, 0x2C0, 0x100);
    s32 clut = 0x7E8C;
    POLY_GT4 *p = D_8012E4C0[b].p[0];
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 28; i++, p++) {
            SetPolyGT4(p);
            p->tpage = tp;
            p->clut = clut;
        }
    }
}
