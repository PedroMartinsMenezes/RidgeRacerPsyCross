/* 0x800264C4: Menu: (grid) the texture coordinates of the backdrop waves' polygons: each cell of the 20 x 28 grid split in 2 x 2 quads of 12 x 12 texels, a checker of two 24-texel columns from v 72, then more rows set from smaller tiles */
/* From rr-decomp src/fn/func_800264C4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef struct { u8 pad[0xC]; u8 u0, v0; u8 pad1[10]; u8 u1, v1; u8 pad2[10]; u8 u2, v2; u8 pad3[10]; u8 u3, v3; u8 pad4[2]; } POLY_GT4;
void backdrop_waves_uv_init(POLY_GT4 (*p)[28])
{
    s32 w = 12;
    s32 i, j, k, l, x, y;
    POLY_GT4 *q;

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 28; j++) {
            y = 0x48;
            for (k = 0; k < 2; k++) {
                x = ((j + i) & 1) * 24;
                for (l = 0; l < 2; l++) {
                    q = &p[i * 2 + k][j * 2 + l];
                    q->u0 = x; q->v0 = y;
                    q->u1 = x; q->v1 = y + w - 1;
                    q->u2 = x + w - 1; q->v2 = y;
                    q->u3 = x + w - 1; q->v3 = y + w - 1;
                    x += w;
                }
                y += w;
            }
        }
    }
    for (i = 3; i < 7; i++) {
        for (j = 2; j < 12; j++) {
            y = (i - 3) * 3 * 8;
            for (k = 0; k < 2; k++) {
                x = (j - 2) * 24;
                for (l = 0; l < 2; l++) {
                    q = &p[i * 2 + k][j * 2 + l];
                    q->u0 = x; q->v0 = y;
                    q->u1 = x; q->v1 = y + w - 1;
                    q->u2 = x + w - 1; q->v2 = y;
                    q->u3 = x + w - 1; q->v3 = y + w - 1;
                    x += w;
                }
                y += w;
            }
        }
    }
}
