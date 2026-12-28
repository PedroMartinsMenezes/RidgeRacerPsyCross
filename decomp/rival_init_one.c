/* 0x800206CC: Rivals: (car, index, list) one rival: its car type from the list (not the player's own, D_8007C25A), racing state, its start position from D_800731C0.. (16 bytes each; other tables for the long courses), track_locate, rival_ai_init */
/* From rr-decomp src/fn/func_800206CC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {            /* the physics / AI state at +0x58 */
    s32 active; u8 p0[8 - 4]; s32 lane, wC, w10, w14; s32 p1; s32 w1C, w20, w24; s32 p2; s32 dist;
    u8  p3[0x44 - 0x30]; s16 h44, h46;
    u8  p4[0x6C - 0x48]; s32 heading;
    u8  p5[0x9C - 0x70]; s16 car;
} Phys;
typedef struct {
    s16    flag, id;        /* flag: 1 racing, 0x25 the music select demo; id: the car model */
    s32    w4;
    s32    dist;            /* +0x08: along the track */
    s32    side;            /* +0x0C: across it */
    VECTOR pos;             /* +0x10 */
    VECTOR rot;             /* +0x20 */
    u8     p0[0x44 - 0x30]; s16 h44; s16 p1; s32 w48, w4C, w50; s32 p2;
    Phys   q;               /* +0x58 */
} Rival;
typedef struct { s32 x, z, y, dist; } GridSlot;
typedef struct { u16 car, b; } GridEntry;
extern GridSlot D_800731C0[];   /* courses 1 / 2 forward */
extern GridSlot D_80073270[];   /* courses 3 / 4 forward */
extern GridSlot D_80073330[];   /* 1 / 2 reversed */
extern GridSlot D_800733E0[];   /* 3 / 4 reversed */
extern GridSlot D_800734A0[];   /* the demo */
extern s16 D_801D77B8;          /* driving direction */
extern s16 D_8007C210;          /* the course */
extern Rival D_8007C258;        /* the player car */
void track_locate(VECTOR *p, VECTOR *rot, s32 pos, s32 *out, s32 *out2);
void rival_ai_init(Phys *q, s32 n, s32 car);

/* rival n on its grid slot (its car from tbl, not the player's), placed on the track */
void rival_init_one(Rival *car, s32 n, GridEntry *tbl)
{
    s32 unused[4];
    Phys *q = &car->q;

    car->w4 = 1;
    car->id = tbl[n].car;
    if (car->id == D_8007C258.id && car->id != 12) {
        car->id = 0;
    }

    car->h44 = 0;
    car->w50 = 0;
    car->w4C = 0;
    car->w48 = 0;
    if (car->flag == 1) {
        if (D_801D77B8 == 0) {
            q->active = 1;
            q->car = tbl[n].car;
            if (D_8007C210 < 3) {
                car->pos.vx = D_800731C0[n].x;
                car->pos.vz = D_800731C0[n].z;
                car->pos.vy -= D_800731C0[n].y;
                car->dist = q->dist = D_800731C0[n].dist;
            } else {
                car->pos.vx = D_80073270[n].x;
                car->pos.vz = D_80073270[n].z;
                car->pos.vy -= D_80073270[n].y;
                car->dist = q->dist = D_80073270[n].dist;
            }
            car->rot.vx = 0;
            car->rot.vy = 0x4B0;
            car->rot.vz = 0;
            q->wC = q->w10 = q->w14 = 0;
            q->w1C = q->w20 = q->w24 = 0;
            q->heading = car->rot.vy;
            q->lane = 0;
            track_locate(&car->pos, &car->rot, q->dist, &car->dist, &car->side);
            rival_ai_init(q, n, car->id);
        } else {
            q->active = 1;
            q->car = tbl[n].car;
            if (D_8007C210 < 3) {
                car->pos.vx = D_80073330[n].x;
                car->pos.vz = D_80073330[n].z;
                car->pos.vy -= D_80073330[n].y;
                q->dist = D_80073330[n].dist;
            } else {
                car->pos.vx = D_800733E0[n].x;
                car->pos.vz = D_800733E0[n].z;
                car->pos.vy -= D_800733E0[n].y;
                car->dist = q->dist = D_800733E0[n].dist;
            }
            car->rot.vx = 0;
            car->rot.vy = 0x56A;
            car->rot.vz = 0;
            q->wC = q->w10 = q->w14 = 0;
            q->w1C = q->w20 = q->w24 = 0;
            q->heading = car->rot.vy;
            if (D_8007C210 >= 3) {
                car->dist = q->dist += 0x7000;
            }
            q->lane = 0;
            track_locate(&car->pos, &car->rot, q->dist, &car->dist, &car->side);
            rival_ai_init(q, n, car->id);
        }
    } else if (car->flag == 0x25) {
        q->active = 1;
        q->car = tbl[n].car;
        car->pos.vx = D_800734A0[n].x;
        car->pos.vy = D_800734A0[n].y;
        car->pos.vz = D_800734A0[n].z;
        car->rot.vx = 0;
        car->rot.vy = 0x400;
        car->rot.vz = 0;
        car->dist = q->dist = D_800734A0[n].dist;
        track_locate(&car->pos, &car->rot, q->dist, &car->dist, &car->side);
        rival_ai_init(q, n, car->id);
    } else {                    /* not racing: parked */
        q->active = -1;
        q->car = tbl[n].car;
        car->pos.vx = D_800731C0[n].x;
        car->pos.vy = D_800731C0[n].y;
        car->pos.vz = D_800731C0[n].z;
        car->rot.vx = 0;
        car->rot.vy = 0;
        car->rot.vz = 0;
        car->dist = 0x23BA;
        q->h46 = 0;
        q->h44 = 0;
    }
}
