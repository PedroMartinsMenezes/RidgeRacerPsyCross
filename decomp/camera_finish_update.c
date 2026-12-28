/* 0x8002CE0C: Camera (guessed: after the finish; called @800154E0): (car, t) a point on the track behind the car (2 * (240 - t) back) circling it as t grows (angle (240 - t) << 5), eased by 1/16 a frame (0x801E90D0), looking at the car; camera_matrix_build, car_draw, tex_swap_plan */
/* From rr-decomp src/fn/func_8002CE0C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 _0[2]; s32 dist; s32 _C; s32 x, y, z; s32 _1C[2]; s32 heading; } Car;
typedef struct { VECTOR pos; s32 rx, ry, rz; } Camera;
extern VECTOR D_801E90D0;   /* the camera point, eased */
extern Camera D_801D9068;
extern char   D_8007C258[]; /* the player car */
void track_point_at(s32 dist, VECTOR *v);
s32  atan2_angle(s32 x, s32 z);
s32  isqrt(s32 n);
void camera_matrix_build(void);
void car_draw(void *car, s32 n);
void tex_swap_plan(s32 dist);

/* after the finish: the camera circles back along the track, looking at the car */
void camera_finish_update(Car *car, s32 t)
{
    VECTOR v;
    s32 a;
    if (t < 150) {
        t = 150;
    }
    t = 240 - t;
    track_point_at(car->dist - t * 2, &v);
    v.vx += rsin(car->heading) / 64;
    v.vz += rcos(car->heading) / 64;
    a = t * 32;
    v.vx += rsin(a) * 60 / 100 / 16;
    v.vz += rcos(a) * 60 / 100 / 16;
    v.vy -= 60;
    D_801E90D0.vx += (v.vx - D_801E90D0.vx) / 16;
    D_801E90D0.vy += (v.vy - D_801E90D0.vy) / 16;
    D_801E90D0.vz += (v.vz - D_801E90D0.vz) / 16;
    D_801D9068.pos = D_801E90D0;
    v.vx = car->x - D_801D9068.pos.vx;
    v.vy = car->y - D_801D9068.pos.vy;
    v.vz = car->z - D_801D9068.pos.vz;
    D_801D9068.ry = 0x400 - atan2_angle(v.vx, v.vz);
    D_801D9068.rx = 0x400 - atan2_angle(v.vy, isqrt(v.vx * v.vx + v.vz * v.vz) >> 6);
    D_801D9068.rz = 0;
    if (D_801D9068.rx > 80) {
        D_801D9068.rx = 80;
    }
    if (D_801D9068.rx < -80) {
        D_801D9068.rx = -80;
    }
    camera_matrix_build();
    car_draw(D_8007C258, 1);
    tex_swap_plan(car->dist);
}
