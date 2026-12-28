/* 0x8002BBA0: Camera by mode (car): 0 trackside TV camera (tv_camera_nearest, looks at the car), 1 bumper (roll from steering), 2 high, 3 chase (heading eased toward the car, pulled back by the impacts / pitch), 4 fixed point 0x80072E80, 5 rear view (heading + 0x800), 15 from the helicopter; then camera_matrix_build, tex_swap_plan, and car_draw in the outside views */
/* From rr-decomp src/fn/func_8002BBA0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
/* jtbl: jtbl_800102D8 */
#include "common.h"
#include "rr.h"

typedef struct { s32 _0[2]; s32 dist; s32 _C; VECTOR pos; VECTOR rot; char _30[0x78]; s32 heading; } Car;
typedef struct { VECTOR pos; VECTOR rot; } Camera;
extern Camera  D_801D9068;
extern VECTOR *D_80173180;  /* the course's TV camera points (pad: their track position) */
extern VECTOR  D_801D80BC;  /* the helicopter */
extern VECTOR  D_80072E80;  /* the fixed camera (pad: its heading) */
extern s32     D_801E90A0;  /* the last mode */
extern s32     D_8007C4D8;  /* the chase camera's heading */
extern s32     D_8012CF70, D_8012CF80, D_8012CFA8, D_8012CF88;   /* body pitch, squat, bumps */
extern u16     D_801D77D0;
extern s32     D_801D80F0, D_8012CD98;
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
s32  angle_diff(s32 a, s32 b);

/* the race camera on the car o: 0 the nearest TV camera, 1 in the car, 2 high behind,
 * 3 the chase camera, 4 fixed, 5 in front, 15 from the helicopter */
void camera_update(s32 mode, Car *o)
{
    s32 pos = o->dist;
    VECTOR v;
    s32 d, a, h;
    switch (mode) {
    case 0:
        D_801D9068.pos = D_80173180[tv_camera_nearest(o)];
        D_801D9068.pos.vy -= cos_bell(dist3d(&D_801D9068.pos, &o->pos) * 2) / 128;
        v.vx = o->pos.vx - D_801D9068.pos.vx;
        v.vy = o->pos.vy - D_801D9068.pos.vy;
        v.vz = o->pos.vz - D_801D9068.pos.vz;
        pos = D_801D9068.pos.pad;
        D_801D9068.rot.vy = 0x400 - atan2_angle(v.vx, v.vz);
        D_801D9068.rot.vx = 0x400 - atan2_angle(v.vy, isqrt(v.vx * v.vx + v.vz * v.vz) >> 6);
        D_801D9068.rot.vz = 0;
        break;
    case 1:
        D_801D9068.pos = o->pos;
        D_801D9068.pos.vy -= 0x18;
        D_801D9068.rot = o->rot;
        D_801D9068.rot.vz -= D_8012CD98 * 2;
        break;
    case 2:
        D_801D9068.pos = o->pos;
        D_801D9068.rot = o->rot;
        D_801D9068.pos.vy -= 0x58;
        D_801D9068.pos.vx += rsin(D_801D9068.rot.vy) * 3 / 4 / 8 / 4;
        D_801D9068.pos.vz += rcos(D_801D9068.rot.vy) * 3 / 4 / 8 / 4;
        D_801D9068.rot.vz = 0;
        D_801D9068.rot.vx += 0x400;
        D_801D9068.pos.vy -= 0x800;
        D_801D9068.rot.vx -= 0xA0;
        break;
    case 3:
        if (mode != D_801E90A0) {
            D_8007C4D8 = o->heading;
        } else if (D_801D77D0 == 0) {
            D_8007C4D8 += angle_diff(D_8007C4D8, o->heading) / 4;
        }
        d = angle_diff(D_8007C4D8, o->rot.vy);
        if (d > 0x400) {
            d = 0x800 - d;
        }
        if (d < -0x400) {
            d = -0x800 - d;
        }
        d /= 6;
        D_801D9068.pos = o->pos;
        D_801D9068.rot = o->rot;
        a = D_801D9068.rot.vx += 0x50 - D_8012CF80 - D_8012CF70 - D_8012CFA8 - D_8012CF88;
        h = rcos(a) * 240 / 4096;
        D_801D9068.pos.vy -= rsin(a) * 480 / 4096;
        D_801D9068.pos.vx -= h * rsin(D_8007C4D8 - d) / 4096;
        D_801D9068.pos.vz -= h * rcos(D_8007C4D8 - d) / 4096;
        D_801D9068.rot.vz = 0;
        D_801D9068.rot.vy = D_8007C4D8;
        break;
    case 4:
        D_801D9068.pos = D_80072E80;
        D_801D9068.rot.vx = 0x400;
        D_801D9068.rot.vz = 0;
        D_801D9068.pos.vy -= 0x800;
        D_801D9068.rot.vy = D_80072E80.pad;
        break;
    case 5:
        D_801D9068.pos = o->pos;
        D_801D9068.rot = o->rot;
        D_801D9068.pos.vy -= 0x10;
        h = rsin(D_8007B1E8 << 4) / 32;
        D_801D9068.pos.vx += rsin(D_801D9068.rot.vy + 0x80) / 24;
        D_801D9068.pos.vz += rcos(D_801D9068.rot.vy + 0x80) / 24;
        D_801D9068.rot.vz = 0;
        D_801D9068.rot.vy += 0x800;
        D_801D9068.rot.vx -= 8;
        break;
    case 15:
        D_801D9068.pos = D_801D80BC;
        D_801D9068.rot.vx = 0x400;
        D_801D9068.rot.vz = 0;
        D_801D9068.pos.vy -= 0x1000;
        D_801D9068.rot.vy = 0x800 - D_801D80F0;
        break;
    }
    camera_matrix_build();
    if (!(mode == 1 && o == (Car *)D_8007C258)) {
        car_draw(D_8007C258, 1);
    }
    tex_swap_plan(pos);
    D_801E90A0 = mode;
}
