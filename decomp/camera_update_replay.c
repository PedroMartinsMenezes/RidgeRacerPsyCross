/* 0x8002C500: Camera (guessed: the replay / attract camera; called @8002B624, @8002B8CC, @8003D0EC, @8003D46C): the same six modes as camera_update (TV, bumper, high, chase, fixed, rear) with other offsets, then camera_matrix_build, car_draw of the player car (except on screens 0x1A / 5) and tex_swap_plan */
/* From rr-decomp src/fn/func_8002C500.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
/* jtbl: jtbl_80010318 */
#include "common.h"
#include "rr.h"

typedef struct { s32 _0[2]; s32 dist; s32 _C; VECTOR pos; VECTOR rot; } Car;
typedef struct { VECTOR pos; VECTOR rot; } Camera;
extern Camera  D_801D9068;
extern VECTOR *D_80173180;  /* the course's TV camera points */
extern VECTOR  D_801D80BC;  /* the helicopter */
extern s32     D_801D80F0;  /* its heading */
extern s32     D_8012CD98;
extern u16     D_8007B1E8;  /* frame counter */
extern u16     D_801D34F8;  /* the game screen */
extern char    D_8007C258[];/* the player car */
s32  tv_camera_nearest(Car *car);
s32  dist3d(VECTOR *a, VECTOR *b);
s32  cos_bell(s32 x);
s32  atan2_angle(s32 x, s32 z);
s32  isqrt(s32 n);
void camera_matrix_build(void);
void car_draw(void *car, s32 n);
void tex_swap_plan(s32 dist);

/* the replay / demo camera on the car o: 0 the nearest TV camera, 1 in the car, 2 behind,
 * 3 in front swaying, 4 from the helicopter, 5 in the car rolling */
void camera_update_replay(s32 mode, Car *o)
{
    s32 pos = o->dist;
    VECTOR v;
    s32 d;
    switch (mode) {
    case 0:
        D_801D9068.pos = D_80173180[tv_camera_nearest(o)];
        D_801D9068.pos.vx += (o->pos.vx - D_801D9068.pos.vx) / 2;
        D_801D9068.pos.vy += (o->pos.vy - D_801D9068.pos.vy) / 2;
        D_801D9068.pos.vz += (o->pos.vz - D_801D9068.pos.vz) / 2;
        D_801D9068.pos.vy -= cos_bell(dist3d(&D_801D9068.pos, &o->pos) * 2) / 128;
        v.vx = o->pos.vx - D_801D9068.pos.vx;
        v.vy = o->pos.vy - D_801D9068.pos.vy;
        v.vz = o->pos.vz - D_801D9068.pos.vz;
        D_801D9068.rot.vy = 0x400 - atan2_angle(v.vx, v.vz);
        D_801D9068.rot.vx = 0x400 - atan2_angle(v.vy, isqrt(v.vx * v.vx + v.vz * v.vz) >> 6);
        D_801D9068.rot.vz = 0;
        break;
    case 1:
        D_801D9068.pos = o->pos;
        D_801D9068.pos.vy -= 0x18;
        D_801D9068.rot = o->rot;
        D_801D9068.rot.vz = -D_801D9068.rot.vz;
        break;
    case 2:
        D_801D9068.pos = o->pos;
        D_801D9068.rot = o->rot;
        D_801D9068.pos.vy -= 0x40;
        D_801D9068.pos.vx -= rsin(D_801D9068.rot.vy) / 16;
        D_801D9068.pos.vz -= rcos(D_801D9068.rot.vy) / 16;
        D_801D9068.rot.vz = 0;
        D_801D9068.rot.vx += 0x40;
        break;
    case 3:
        D_801D9068.pos = o->pos;
        D_801D9068.rot = o->rot;
        D_801D9068.pos.vy -= 0x40;
        d = rsin(D_8007B1E8 << 4) / 32;
        D_801D9068.pos.vx += rsin(d + D_801D9068.rot.vy) / 12;
        D_801D9068.pos.vz += rcos(d + D_801D9068.rot.vy) / 12;
        D_801D9068.rot.vz = 0;
        D_801D9068.rot.vy += 0x800;
        D_801D9068.rot.vx += 0x10;
        break;
    case 4:
        D_801D9068.pos = D_801D80BC;
        D_801D9068.rot.vx = 0x400;
        D_801D9068.rot.vz = 0;
        D_801D9068.pos.vy -= 0x1000;
        D_801D9068.rot.vy = 0x800 - D_801D80F0;
        break;
    case 5:
        D_801D9068.pos = o->pos;
        D_801D9068.pos.vy -= 0x18;
        D_801D9068.rot = o->rot;
        D_801D9068.rot.vz -= D_8012CD98 * 2;
        break;
    }
    camera_matrix_build();
    if (!(mode == 1 && o == (Car *)D_8007C258) && D_801D34F8 != 0x1A && D_801D34F8 != 5) {
        car_draw(D_8007C258, 1);
    }
    tex_swap_plan(pos);
}
