/* 0x8002ED1C: Menu: the 3D controller (pad, or NeGcon twisting with the live twist / a demo sway on screens 0x24 / 0x27), turned by D_801E91E0, lit (controller_light_set), model_draw_at */
/* From rr-decomp src/fn/func_8002ED1C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern s32 D_801D9068, D_801D906C, D_801D9070;  /* camera x, y, z */
extern s32 D_801D9078, D_801D907C, D_801D9080;  /* camera pitch, heading, roll */
extern u16 D_801D34F8;      /* the game screen */
extern u16 D_8007B1E8;      /* frame counter */
extern u8  D_801D35A9;      /* pad type: 0x41 digital, 0x23 NeGcon */
extern s32 D_801E91E0;      /* the model's turn */
extern s32 D_801E91D8;      /* its tilt */
extern MATRIX D_801E91F0;   /* the camera matrix */
extern s16 D_801733D0, D_8012D0B0, D_801D35BC;
extern s16 D_800771CC[];
extern s32 D_800743A8[];
extern char D_800771D4[];
void camera_matrix_build(void);
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void ScaleMatrix(MATRIX *m, VECTOR *s);
void controller_light_set(MATRIX *m);
void model_draw_at(VECTOR *pos, MATRIX *m, s32 model, s32 arg);

/* the controller model of the key config / NeGcon screens: the pad (0xCC), or the NeGcon's two
 * halves twisting (0xF5 / 0xF6, with show their buttons 0x8C / 0x8D) */
void controller_model_draw(s32 show)
{
    VECTOR sc;
    MATRIX m1;
    MATRIX m2;
    VECTOR pos;
    s32 a;
    pos.vz = 0;
    pos.vy = 0;
    pos.vx = 0;
    D_801D9070 = 0;
    D_801D906C = 0;
    D_801D9068 = 0;
    D_801D9080 = 0;
    D_801D907C = 0;
    D_801D9078 = 0;
    D_801D9070 = -0xDC0;
    if (D_801D34F8 == 0x24 || D_801D34F8 == 0x27) {
        D_801D9070 = -0x9C0;
    }
    D_801D906C = -0xA0;
    camera_matrix_build();
    if (D_801D35A9 == 0x41) {
        matrix_rot_x(&m1, -0x40);
        matrix_rot_y(&m2, D_801E91E0 + 0x400);
        MulMatrix2(&m2, &m1);
        MulMatrix2(&D_801E91F0, &m1);
        sc.vz = 0x1000;
        sc.vy = 0x1000;
        sc.vx = 0x1000;
        ScaleMatrix(&m2, &sc);
        MulMatrix2(&m2, &m1);
        controller_light_set(&m1);
        model_draw_at(&pos, &m1, 0xCC, 0);
    } else if (D_801D35A9 == 0x23) {
        if (D_801D34F8 == 0x27) {
            a = rsin(D_8007B1E8 << 4) * D_800771CC[D_801733D0] / 512;
        } else if (D_801D34F8 == 0x24) {
            a = (rsin(D_8007B1E8 << 4) << 4) * D_800743A8[D_8012D0B0] / 4096;
        } else {
            a = D_801D35BC * 8;
        }
        matrix_rot_x(&m1, a - 0x40 + D_801E91D8);
        matrix_rot_y(&m2, D_801E91E0 + 0x400);
        MulMatrix2(&m2, &m1);
        MulMatrix2(&D_801E91F0, &m1);
        sc.vz = 0x1000;
        sc.vy = 0x1000;
        sc.vx = 0x1000;
        ScaleMatrix(&m2, &sc);
        MulMatrix2(&m2, &m1);
        controller_light_set(&m1);
        model_draw_at(&pos, &m1, 0xF5, 0);
        if (show) {
            model_draw_at(&pos, &m1, 0x8C, 0);
        }
        matrix_rot_x(&m1, D_801E91D8 - (a + 0x40));
        matrix_rot_y(&m2, D_801E91E0 + 0x400);
        MulMatrix2(&m2, &m1);
        MulMatrix2(&D_801E91F0, &m1);
        sc.vz = 0x1000;
        sc.vy = 0x1000;
        sc.vx = 0x1000;
        ScaleMatrix(&m2, &sc);
        MulMatrix2(&m2, &m1);
        controller_light_set(&m1);
        model_draw_at(&pos, &m1, 0xF6, 0);
        if (show) {
            model_draw_at(&pos, &m1, 0x8D, 0);
        }
    } else {
        hud_label(0x88, 0x78, D_800771D4, 0x7F);
    }
}
