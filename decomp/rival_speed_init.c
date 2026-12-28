/* 0x80020B88: Rivals: (car, index, list, table) a rival's top speed +0xF8 from its car type (cars 0 and 11 slower unless D_801D35D0; one car in three, by the seed D_801D7608, 4% faster) and its handling values from the table (24 bytes per type) */
/* From rr-decomp src/fn/func_80020B88.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s32 a, spd, b, c, d, e, f; } Tab;
typedef struct { u8 _00[0xA0]; s32 spd, b, c, x104, d, e, f; } Phys;
typedef struct { s16 on; s16 _2; u8 _4[0x54]; Phys ph; } Rival;
extern s32 D_801D7608;
extern s16 D_801D35D0;
#define T(n) ((s32 *)((u8 *)tab + (o = k * 24)))[n]

/* the rival's speeds from its car's row of tab (24 bytes a row); every third rival 4% faster */
void rival_speed_init(Rival *car, s32 i, s32 *sel, s32 (*tab)[6])
{
    s32 k = sel[i];
    s32 s, t, bonus, o;
    Phys *q;
    s32 *e;
    if (k == 12) {
        k = 0;
    }
    q = &car->ph;
    s = T(1);
    t = s * 8;
    car->ph.spd = t;
    bonus = (i % 3 == D_801D7608 % 3) * 4;
    if (i == 0 || i == 11) {
        if (D_801D35D0 == 0) {
            car->ph.spd = t * 95 / 100;
        }
    } else {
        car->ph.spd = bonus * t / 100 + t;
    }
    e = (s32 *)((u8 *)tab + (o = k * 24));
    q->b = e[2];
    q->c = e[3];
    q->d = e[4];
    q->e = e[5] * 8;
    q->f = e[6] * 8;
    if (car->on == 0) {
        q->c = 0; q->b = 0; q->spd = 0;
        q->f = 0; q->e = 0; q->d = 0;
    }
}
