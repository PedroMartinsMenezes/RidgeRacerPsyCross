/* 0x8001D928: Menu (guessed: the transmission shifter): 3D models with shadows animated by D_801E91C0 */
/* From rr-decomp src/fn/func_8001D928.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s16 h0, body, h4, parts, h8, len, pad[2]; } CarModel;
extern s32 D_801D9068, D_801D906C, D_801D9070;  /* camera x, y, z */
extern s32 D_801D9078, D_801D907C, D_801D9080;  /* camera pitch, heading, roll */
extern u16 D_801E91C0;      /* the slide between the two cars */
extern u16 D_8007B1E8;      /* frame counter: the wheels */
extern s16 D_801D7E18;      /* the cars' turn */
extern CarModel D_80059228[];
extern MATRIX D_801E91F0;   /* the camera matrix */
void camera_matrix_build(void);
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void model_draw_at(VECTOR *pos, MATRIX *m, s32 model, s32 arg);
void model_draw_shadow_at(VECTOR *pos, MATRIX *m, s32 model, s32 arg);
void psyq_8004315C(MATRIX *m, SVECTOR *v, VECTOR *out);   /* ApplyMatrix */

/* race setup: two cars side by side (a, b; -1 the black car), sliding while the choice changes */
void setup_shifter_draw(s32 a, s32 b)
{
    MATRIX m0;
    MATRIX m1;
    MATRIX m2;
    VECTOR pos;
    VECTOR v;
    SVECTOR sv;
    s32 i, n, x;
    CarModel *m;
    D_801D9070 = 0;
    D_801D906C = 0;
    D_801D9068 = 0;
    D_801D9080 = 0;
    D_801D907C = 0;
    D_801D9078 = 0;
    D_801D906C = -0x60;
    D_801D9070 = -0x30;
    D_801D9078 = 0x100;
    camera_matrix_build();
    x = -(D_801E91C0 * 3 / 256);
    for (i = 0; i < 2; i++, x += 0x300) {
        n = i == 0 ? a : b;
        if (n == -1) {
            n = 12;
        }
        if (n < 13) {
            m = &D_80059228[n];
            matrix_rot_x(&m0, 0);
            matrix_rot_y(&m1, D_801D7E18);
            MulMatrix2(&m1, &m0);
            m2 = m0;
            MulMatrix2(&D_801E91F0, &m0);
            pos.vx = x - rsin(D_801D7E18) / 28;
            pos.vy = 0;
            pos.vz = rcos(D_801D7E18) / 28 + 0x230;
            model_draw_at(&pos, &m0, m->body, 0);
            if (n < 12) {
                model_draw_at(&pos, &m0, m->parts, 0);
            }
            model_draw_shadow_at(&pos, &m0, m->parts + 2, 0);
            model_draw_shadow_at(&pos, &m0, m->parts + 2, 0);
            model_draw_at(&pos, &m0, m->parts + 3, 0);
            matrix_rot_x(&m1, D_8007B1E8 << 6);
            MulMatrix2(&m0, &m1);
            model_draw_at(&pos, &m1, m->parts + 1, 0);      /* front wheels */
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = D_80059228[n].len;
            psyq_8004315C(&m2, &sv, &v);
            pos.vx += v.vx;
            pos.vy += v.vy;
            pos.vz += v.vz;
            model_draw_at(&pos, &m1, m->parts + 1, 0);      /* back wheels */
        }
    }
}
