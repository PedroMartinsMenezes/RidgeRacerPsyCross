/* 0x8002D134: Loading minigame (the shooter played while the disc loads): its state D_80173148 = D_801D8360: 256 stars, the ship (x 0x280, y 0x400), shot off, the 14 enemies of the formation 0x800741D0, 8 enemy shots off, brightness 0xFF; printf %d > %d */
/* From rr-decomp src/fn/func_8002D134.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b; } E4;
typedef struct { s16 a, b; s32 c; } E8;
typedef struct {
    s32 w0, w4; E4 e[0x300]; s16 hC08, hC0A, hC0C, _c0e, hC10, hC12, hC14, _c16, hC18, hC1A; E8 f[14]; s16 g[24]; s16 hCBC, hCBE;
} Tbl;
typedef struct { s32 a; s16 b; s16 c; } Src;
extern Tbl D_801D8360, *D_80173148; extern s32 D_801D8364; extern Src D_800741D0[]; extern char D_80010330[];
s32 printf(const char *, ...);
void galaxian_init(void) {
    Src *s = D_800741D0;
    s32 i;
    Tbl *t;
    printf(D_80010330, 0xCF0, 0xCC0);
    t = &D_801D8360;
    D_80173148 = t;
    t->w0 = 0;
    D_801D8364 = 0;
    for (i = 0; i < 0x100; i++) t->e[i * 3].a = 0;
    D_80173148->hC08 = 0x140;
    D_80173148->hC0A = 0x440;
    D_80173148->hC0C = 1;
    D_80173148->hC10 = 0x280;
    D_80173148->hC12 = 0x400;
    D_80173148->hC14 = -2;
    D_80173148->hC18 = 0x280;
    D_80173148->hC1A = -0x100;
    for (i = 0; i < 14; i++, s++) {
        D_80173148->f[i].a = 0;
        D_80173148->f[i].b = s->b;
    }
    for (i = 0; i < 8; i++) D_80173148->g[i * 3 + 1] = -1;
    D_80173148->hCBE = 0xFF;
}
