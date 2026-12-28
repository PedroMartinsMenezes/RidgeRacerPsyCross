/* 0x80024954: Rivals: keeps the car with the most laps and progress (the leader) */
/* From rr-decomp src/fn/func_80024954.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[8]; s32 w8; u8 _c[0x9C - 0xC]; s16 h9C; } Car;
extern s16 D_801D77B8, D_8007C210;
s32 race_leader_compare(Car *p, s16 *lap, s32 *best) {
    s32 r = 0;
    s16 a = p->h9C;
    s16 b = *lap;
    s32 x;
    if (b < a) {
        *lap = a;
        if (D_801D77B8 == 0) {
            x = p->w8;
            if (x < 0x2800) {
                *best = x + (D_8007C210 >= 3 ? 0x17000 : 0x10000);
                r = 1;
            } else {
                *best = x;
                r = 1;
            }
        } else if (D_801D77B8 == 1) {
            x = p->w8;
            if (x > 0xB0FF) {
                *best = x;
                r = 1;
            } else {
                *best = x + (D_8007C210 >= 3 ? 0x17000 : 0x10000);
                r = 1;
            }
        }
    } else if (b == a) {
        if (D_801D77B8 == 0) {
            x = p->w8;
            if (x < 0x2800) x += (D_8007C210 >= 3 ? 0x17000 : 0x10000);
            if (x < *best) {
                *best = x;
                r = 1;
            }
        } else if (D_801D77B8 == 1) {
            x = p->w8;
            if (x <= 0xB0FF) x += (D_8007C210 >= 3 ? 0x17000 : 0x10000);
            if (*best < x) {
                *best = x;
                r = 1;
            }
        }
    }
    return r;
}
