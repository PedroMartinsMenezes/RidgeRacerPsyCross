/* 0x80024AD4: Rivals: whether car i is ahead of the player (laps, then lap progress) */
/* From rr-decomp src/fn/func_80024AD4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 h0; s16 h2; s32 _4; s32 w8; u8 _c[0x9C - 0xC]; s16 h9C; u8 _9e[0x114 - 0x9E]; } Car;
extern Car D_801E9250[]; extern s16 D_8007C32C, D_8007C25A, D_801D77B8, D_8007C210; extern s32 D_8007C260;
s16 rival_order_vs_player(s16 i) {
    Car *c = &D_801E9250[i];
    s32 h = c->h9C;
    s32 d = D_8007C32C;
    s16 r = 0;
    s32 x, y;
    if (d < h) {
        r = c->h2;
    } else if (h < d) {
        r = D_8007C25A;
    } else if (h == d) {
        if (D_801D77B8 == 0) {
            x = c->w8;
            if (x < 0x2800) x += (D_8007C210 >= 3 ? 0x17000 : 0x10000);
            y = D_8007C260;
            if (y < 0x2800) y += (D_8007C210 >= 3 ? 0x17000 : 0x10000);
            if (x < y) r = c->h2;
            else r = D_8007C25A;
        } else if (D_801D77B8 == 1) {
            x = c->w8;
            if (x <= 0xB0FF) x += (D_8007C210 >= 3 ? 0x17000 : 0x10000);
            y = D_8007C260;
            if (y <= 0xB0FF) y += (D_8007C210 >= 3 ? 0x17000 : 0x10000);
            if (y < x) r = c->h2;
            else r = D_8007C25A;
        }
    }
    return r;
}
