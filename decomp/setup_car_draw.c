/* 0x8001DD6C: Menu: the chosen car model turning (heading D_801D7E18), scaled 4x, camera 0x300 away */
/* From rr-decomp src/fn/func_8001DD6C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern s32 D_801D9068, D_801D906C, D_801D9070;  /* camera x, y, z */
extern s32 D_801D9078, D_801D907C, D_801D9080;  /* camera pitch, heading, roll */
extern s16 D_801D7E18;                          /* the car's turn */
extern MATRIX D_801E91F0;                       /* the camera matrix */
void camera_matrix_build(void);
void matrix_rot_y(MATRIX *m, s32 a);
void matrix_rot_x(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void ScaleMatrix(MATRIX *m, VECTOR *s);
void model_draw_at(VECTOR *pos, MATRIX *m, s32 model, s32 arg);

/* race setup: the turning car model (0xCA, and 0xCB on some cars) */
void setup_car_draw(s32 car) {
    VECTOR s;
    MATRIX m1;
    MATRIX m2;
    VECTOR pos;
    D_801D9068 = D_801D906C = D_801D9070 = 0;
    D_801D9078 = D_801D907C = D_801D9080 = 0;
    D_801D9070 = -0x300;
    camera_matrix_build();
    matrix_rot_y(&m1, D_801D7E18);
    matrix_rot_x(&m2, 0x80);
    MulMatrix2(&m2, &m1);
    MulMatrix2(&D_801E91F0, &m1);
    s.vx = s.vy = s.vz = 0x4000;
    ScaleMatrix(&m2, &s);
    MulMatrix2(&m2, &m1);
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    model_draw_at(&pos, &m1, 0xCA, 0);
    if (((car - 1) / 2) & 1) {
        model_draw_at(&pos, &m1, 0xCB, 0);
    }
}
