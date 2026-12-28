/* 0x800275F0: Car: drift target heading toward the track point 0x180 ahead (or behind, D_801D7E48), offset by the lateral position */
/* From rr-decomp src/fn/func_800275F0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {
    u8  _00[8];
    s32 dist;               /* +0x08: distance along the track */
    s32 side;               /* +0x0C: offset across it */
    s32 x;                  /* +0x10 */
    s32 _14;
    s32 z;                  /* +0x18 */
    u8  _1C[0x58 - 0x1C];
    s32 w[21];              /* +0x58: the physics state; [20] = +0xA8 the aim */
} Car;

extern s32 D_801D7E48;      /* driving the course backwards */
void track_point_at(s32 dist, VECTOR *v);
s32  track_heading_avg(s32 dist);
s32  atan2_angle(s32 x, s32 z);
s32  angle_diff(s32 a, s32 b);

/* turns the car's aim towards the track point 0x180 ahead */
void car_drift_aim(Car *car) {
    VECTOR v;
    s32 side = car->side;
    s32 dist = car->dist;
    s32 *w = car->w;
    s32 a;
    if (D_801D7E48) {
        a = dist + 0x180;
    } else {
        a = dist - 0x180;
    }
    track_point_at(a, &v);
    a = track_heading_avg(a);
    v.vx += rcos(a) * side / 2048;
    v.vz -= rsin(a) * side / 2048;
    w[20] += angle_diff(w[20], 0x400 - atan2_angle(v.vx - car->x, v.vz - car->z)) / 5;
}
