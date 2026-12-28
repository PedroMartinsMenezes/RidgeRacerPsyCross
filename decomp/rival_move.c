/* 0x80024230: Rivals: velocity from heading and speed, new position located on the track (track_locate), lap update (rival_lap_update) */
/* From rr-decomp src/fn/func_80024230.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {            /* the physics state at +0x58 */
    u8  p0[8]; s32 w8, wC; s32 p1; s32 w14; u8 p2[0x20 - 0x18]; s32 w20, w24; s32 p3; s32 w2C, w30;
    u8  p4[0x42 - 0x34]; s16 h42; u8 p5[0x50 - 0x44]; s16 jumping;
    u8  p6[0x64 - 0x52]; s32 w64; u8 p7[0x8C - 0x68]; s16 air, bounce; s32 w90, vy;
} Phys;
typedef struct {
    u8     p0[8];
    s32    dist, side;      /* +0x08: along / across the track */
    VECTOR pos;             /* +0x10 */
    VECTOR rot;             /* +0x20 */
    u8     p1[0x38 - 0x30];
    s32    wheel;           /* +0x38 */
    s32    p2;
    s32    y;               /* +0x40 */
    u8     p3[0x58 - 0x44];
    union {
        Phys ph;
        struct { u8 p0[0x60 - 0x58]; s32 w60, vx; s32 p1; s32 vz; u8 p2[0x78 - 0x70]; s32 dir;
            u8 p3[0x84 - 0x7C]; s32 w84, speed; u8 p4[0xA8 - 0x8C]; s16 hA8; u8 p5[0xC4 - 0xAA]; s32 heading;
            u8 p6[0x100 - 0xC8]; s32 w100; } c;
    } u;
} Rival;
extern s16 D_801D77B8;      /* driving direction */
extern s32 D_801E90E0;      /* track length (in 0x100 units) */
void track_locate(VECTOR *p, VECTOR *rot, s32 pos, s32 *out, s32 *out2);
void rival_lap_update(Rival *r, s32 off);

/* one frame of a rival's movement: speed along its heading, the track's height and pitch, jumps */
void rival_move(Rival *car)
{
    VECTOR p;
    VECTOR r;
    s32 pos;
    s32 w;
    s32 y, s;
    Phys *q = &car->u.ph;

    if (car->u.c.hA8 == 1) {
        car->u.c.speed += car->u.c.w100 / 3;
    }
    car->u.c.vx = rsin(car->u.c.heading) * car->u.c.speed / 256 / 256;
    car->u.c.vz = rcos(car->u.c.heading) * car->u.c.speed / 256 / 256;
    p.vx = car->pos.vx + car->u.c.vx;
    p.vz = car->pos.vz + car->u.c.vz;
    r.vy = car->u.c.heading;
    track_locate(&p, &r, car->u.c.w84, &pos, &w);
    rival_lap_update(car, w);
    if (D_801D77B8 == 0) {
        car->u.c.vx += rcos(car->u.c.dir) * car->u.c.w60 / 2048;
        car->u.c.vz -= rsin(car->u.c.dir) * car->u.c.w60 / 2048;
    } else if (D_801D77B8 == 1) {
        car->u.c.vx -= rcos(car->u.c.dir) * car->u.c.w60 / 2048;
        car->u.c.vz += rsin(car->u.c.dir) * car->u.c.w60 / 2048;
    }
    p.vx = car->pos.vx + q->wC;
    p.vz = car->pos.vz + q->w14;
    y = p.vy - 8;
    if (q->jumping == 1) {
        q->air++;
        p.vy = q->vy / 8 + car->pos.vy;
        q->vy += 10;
        if (q->vy > 0 && y < p.vy) {    /* landed */
            q->jumping = 0;
            q->bounce = 20;
            q->w90 = q->air * 8;
        }
    }
    if (q->bounce) {
        s = q->bounce * q->w90 / 128;
        r.vx += s + rsin(q->bounce * 3 * 4096 / 20) * s / 2048;
        q->bounce--;
    }
    if (q->jumping != 1) {
        p.vy = y;
    }
    car->y = y;
    car->pos = p;
    car->rot = r;
    if (q->h42 != -3) {
        car->rot.vy = q->w20 + q->w64;
    } else {
        car->rot.vy = q->w20;
    }
    car->rot.vz = q->w24;
    car->wheel = (car->wheel + q->w30) & 0xFFF;
    if (q->w30 > 800) {
        car->wheel |= 0x1000;
    }
    q->w2C = car->dist;
    car->dist = ((D_801E90E0 << 16) + pos) % (D_801E90E0 << 8);
    car->side = w + q->w8;
}
