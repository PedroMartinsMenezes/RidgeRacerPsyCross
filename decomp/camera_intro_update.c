/* 0x8002CB30: Camera (guessed: race-start approach; called @80015068): camera 0x801D9068 from the car (position raised 0x18, rotation +0x20..), pulled away by k = 90 - t (x - 8k, y - 3k^2/64, z + 2k), roll sign flipped each frame; camera_matrix_build, then tex_swap_plan for the car's track position */
/* From rr-decomp src/fn/func_8002CB30.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 _0[2]; s32 dist; s32 _C; VECTOR pos; VECTOR rot; } Car;
typedef struct { VECTOR pos; VECTOR rot; } Camera;
extern Camera D_801D9068;
void camera_matrix_build(void);
void tex_swap_plan(s32 dist);

/* the race intro: the camera flies in on the player car over 90 frames (n counts up) */
void camera_intro_update(Car *car, s32 n)
{
    s32 d = 90 - n;
    s32 k;
    s32 unused[4];
    D_801D9068.pos = car->pos;
    D_801D9068.pos.vy -= 24;
    D_801D9068.rot = car->rot;
    D_801D9068.rot.vz = -D_801D9068.rot.vz;
    D_801D9068.rot.vx = D_801D9068.rot.vx;
    k = d * d / 64;
    D_801D9068.pos.vx -= d * 8;
    D_801D9068.pos.vz += d * 2;
    D_801D9068.pos.vy -= k * 3;
    camera_matrix_build();
    tex_swap_plan(car->dist);
}
