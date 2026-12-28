/* 0x8001B374: Car: the car's corners against the other cars (table at 0x801E9250, 0x114 bytes each, state 1 = racing); impact and sound on contact */
/* From rr-decomp src/fn/func_8001B374.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct {
    s16 active; s16 _2; u8 _4[8]; s32 pos; s32 x; s32 y; s32 z; u8 _1c[8]; s32 ang;
    u8 _28[0x1C]; s16 hit; s16 _46; VECTOR v48; s32 f58; u8 _5c[4]; VECTOR v60;
    u8 _70[0x18]; s32 f88; u8 _8c[0x14]; s32 spd; u8 _a4[0x1C]; s32 fC0; u8 _c4[0x114 - 0xC4];
} Car;
typedef struct { s32 v[6][2]; } Pts;
extern Pts D_80010128;
extern Car D_801E9250[];
extern s16 D_801D77B8;
s32 rsin(s32); s32 rcos(s32);
s32 angle_absdiff(s32, s32);
void car_impact_start(s32, Car *);
void sfx_start(s32);
s16 car_cars_collide(Car *me) {
    Pts pts;
    s16 k;
    s16 j;
    s16 hit;
    Car *o;
    s32 jj, a, b, ang, a2, x, z, t, y, v;
    pts = D_80010128;
    o = D_801E9250;
    hit = 0;
    for (k = 0; k < 12; k++, o++) {
        if (o->active != 1) goto next;
        if (D_801E9250[k].f58 != 1) goto next;
        for (j = 0; j < 6; j++) {
            jj = j;
            a = pts.v[jj][1];
            b = pts.v[jj][0];
            ang = me->ang & 0xFFF;
            x = (rcos(ang) * a + rsin(ang) * b) / 4096;
            z = (-rsin(ang) * a + rcos(ang) * b) / 4096;
            x += me->x;
            z += me->z;
            a2 = D_801E9250[k].ang & 0xFFF;
            a = x - D_801E9250[k].x;
            b = z - D_801E9250[k].z;
            x = (rcos(a2) * a - rsin(a2) * b) / 4096;
            z = (rsin(a2) * a + rcos(a2) * b) / 4096;
            y = D_801E9250[k].y;
            if (me->y < y - 15) continue;
            if (me->y > y + 15) continue;
            if ((u32)(x + 25) >= 51) continue;
            if ((u32)(z + 21) >= 102) continue;
            if (jj >= 4) {
                if ((u32)(angle_absdiff(a2, ang) + 0x4FF) < 0x9FF) {
                    hit = 1;
                    D_801E9250[k].hit = 1;
                    D_801E9250[k].v48 = me->v60;
                    if (o->pos > me->pos) D_801E9250[k].fC0 = 2; else D_801E9250[k].fC0 = -2;
                    if (D_801D77B8 == 1) {
                        D_801E9250[k].fC0 = -D_801E9250[k].fC0;
                    }
                    car_impact_start(2, me);
                    goto next;
                }
                if (D_801E9250[k].f88 < 800) {
                    hit = 1;
                    D_801E9250[k].hit = 1;
                    car_impact_start(2, me);
                    goto next;
                }
                D_801E9250[k].hit = 1;
                D_801E9250[k].v48.vx = D_801E9250[k].v60.vy << 8;
                D_801E9250[k].v48.vz = D_801E9250[k].v60.pad << 8;
                D_801E9250[k].f88 = D_801E9250[k].f88 * 2 / 3;
                if (o->pos > me->pos) D_801E9250[k].fC0 = 6; else D_801E9250[k].fC0 = -6;
                if (D_801D77B8 == 1) {
                    D_801E9250[k].fC0 = -D_801E9250[k].fC0;
                }
                goto next;
            } else {
                D_801E9250[k].hit = 1;
                D_801E9250[k].f88 = D_801E9250[k].f88 / 2;
                D_801E9250[k].v48.vx = D_801E9250[k].v60.vy << 8;
                D_801E9250[k].v48.vz = D_801E9250[k].v60.pad << 8;
                o->v48.vx /= 3;
                o->v48.vy /= 3;
                o->v48.vz /= 3;
                if (o->pos > me->pos) D_801E9250[k].fC0 = 7; else D_801E9250[k].fC0 = -7;
                if (D_801D77B8 == 1) {
                    D_801E9250[k].fC0 = -D_801E9250[k].fC0;
                }
                goto next;
            }
        }
    next:
        if (hit == 1) break;
    }
    if (hit) {
        sfx_start(me->spd > 800 ? 0x17 : 0x18);
    }
    return hit;
}
