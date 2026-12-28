/* 0x80038F24: Objects: draws the plane (pitch -0xC0, heading 0xF00), fogged or not */
/* From rr-decomp src/fn/func_80038F24.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 n, _4; s32 pos[3]; } Plane;
extern Plane  D_801D3588;
extern MATRIX D_801E91F0;   /* the camera matrix */
extern s16    D_80173164;   /* no fog */
extern s32    D_80173318;   /* number of models */
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, s32 *pos, MATRIX *m);
s32  model_draw(s32 cursor, s32 env, s32 model, s32 arg);
s32  model_draw_fog(s32 cursor, s32 env, s32 model, s32 arg);

#define SCRATCH_CURSOR  (*GADDR(s32 *, 0x1F800000))   /* next free primitive */
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

void plane_draw(void) {
    MATRIX m1;
    MATRIX m2;
    if (D_801D3588.n > 0) {
        matrix_rot_x(&m1, -0xC0);
        matrix_rot_y(&m2, 0xF00);
        MulMatrix2(&m2, &m1);
        MulMatrix2(&D_801E91F0, &m1);
        if (D_80173164) {
            obj_set_matrix(SCRATCH_MATRIX, D_801D3588.pos, &m1);
            SCRATCH_CURSOR = model_draw(SCRATCH_CURSOR, 0x1F800038, D_80173318 >= 0xFC ? 0xFB : 1, 0);
        } else {
            obj_set_matrix(SCRATCH_MATRIX, D_801D3588.pos, &m1);
            SCRATCH_CURSOR = model_draw_fog(SCRATCH_CURSOR, 0x1F800038, D_80173318 >= 0xBF ? 0xBE : 1, 0);
        }
    }
}
