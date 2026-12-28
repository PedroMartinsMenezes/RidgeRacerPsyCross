/* 0x8003B59C: Menu: the name entry's 3D: a wheel of 40 letter models (model 0xF4 - i, turned by D_801D35D8) and the three chosen letters (D_801D7770, models + 0x8C), the current one bobbing */
/* From rr-decomp src/fn/func_8003B59C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern s32 D_801D9068, D_801D906C, D_801D9070;  /* camera x, y, z */
extern s32 D_801D9078, D_801D907C, D_801D9080;  /* camera pitch, heading, roll */
extern s32 D_80173138, D_801D35D8, D_8012CF60;
extern u16 D_80173310;      /* frame counter */
extern u8  D_801D7770[];    /* the initials entered */
extern MATRIX D_801E91F0;   /* the camera matrix */
void camera_matrix_build(void);
void matrix_rot_y(MATRIX *m, s32 a);
void matrix_rot_z(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void model_draw_at(VECTOR *pos, MATRIX *m, s32 model, s32 arg);

/* the initials screen: the wheel of 40 letters (models 0xF4 - i) and the three letters entered */
void name_entry_wheel_draw(void)
{
    VECTOR unused;
    MATRIX m1;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    MATRIX m5;
    VECTOR pos;
    s32 i, c, ang, t, x, u;
    D_801D9070 = 0;
    D_801D906C = 0;
    D_801D9068 = 0;
    D_801D9080 = 0;
    D_801D907C = 0;
    D_801D9078 = 0;
    D_801D906C = -0x600;
    D_801D9078 = 0x80;
    D_801D9070 = D_80173138 * 32 - 0x2400;
    D_801D9080 = D_80173138 * 8;
    camera_matrix_build();
    for (i = 0; i < 40; i++) {
        c = (i + (D_801D35D8 + 0x80) / 256) % 40;
        ang = (i << 12) / 40 + (D_801D35D8 << 4) / 40;
        matrix_rot_y(&m1, ang);
        MulMatrix2(&D_801E91F0, &m1);
        matrix_rot_y(&m3, ang + 0x800);
        MulMatrix2(&D_801E91F0, &m3);
        pos.vx = rsin(ang) * 5 / 2;
        t = rcos(ang) * 2;
        pos.vz = t - 0x3000;
        if (c == 20) {              /* the letter under the cursor: in front */
            pos.vz = t - 0x4800;
            pos.vx = 0;
        }
        pos.vy = rsin((i << 13) / 40 + (D_80173310 << 4)) / 2 - (u = pos.vz / 4 + 0x1400);
        if (c == 20) {
            pos.vy = -0x1000;
        }
        model_draw_at(&pos, &m1, 0xF4 - i, 0);
        model_draw_at(&pos, &m3, 0xF4 - i, 0);
    }
    for (i = 0, x = -0xC00; i < 3; x += 0xC00, i++) {
        matrix_rot_y(&m1, 0x800);
        if (D_8012CF60 == i) {
            matrix_rot_z(&m2, rsin(D_80173310 << 5) / 32);
        } else {
            matrix_rot_z(&m2, 0);
        }
        MulMatrix2(&m2, &m1);
        MulMatrix2(&D_801E91F0, &m1);
        pos.vx = x;
        pos.vz = -0x6400;
        pos.vy = -0x100;
        if (D_8012CF60 == i) {
            pos.vy += rsin(D_80173310 << 6) / 4;
        }
        model_draw_at(&pos, &m1, D_801D7770[i] + 0x8C, 0x1410000);
    }
}
