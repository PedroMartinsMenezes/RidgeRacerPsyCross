/* 0x80015D10: Render: a car with its rotation (pitch, heading, roll), models from 0x8005932C per car type */
/* From rr-decomp src/fn/func_80015D10.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {
    s16    _0;
    s16    model;           /* +0x02 */
    s32    _4[3];
    VECTOR pos;             /* +0x10 */
    s32    rx, ry, rz;      /* +0x20 */
    s32    _2C[3];
    s32    wheel;           /* +0x38: wheel turn */
} Car;
typedef struct { s16 a, len; s16 pad[6]; } CarModel;
typedef struct { s16 l[5]; } Lod;   /* the low-detail models: body, glass, wheel... */
extern Lod      D_8005932C[];
extern CarModel D_80059230[];
extern MATRIX   D_801E91F0; /* the camera matrix */
extern s32      D_80173318; /* number of models */
extern s32      D_1F800000; /* the scratchpad's primitive cursor */
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_z(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, VECTOR *pos, MATRIX *m);
s32  model_draw(s32 cursor, void *env, s32 model, s32 arg);
void psyq_8004315C(MATRIX *m, SVECTOR *v, VECTOR *out);   /* ApplyMatrix */

#define SCRATCH_ENV     GADDR(void *, 0x1F800038)
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

/* a far car: body and glass, then the front and back wheels (one model, drawn twice) */
void car_draw_lod(Car *c)
{
    MATRIX m0;
    MATRIX m1;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    SVECTOR sv;
    VECTOR pos;
    Lod *lod = &D_8005932C[c->model];
    matrix_rot_x(&m0, c->rx);
    matrix_rot_y(&m3, 0x800 - c->ry);
    MulMatrix2(&m0, &m3);
    m0 = m3;
    MulMatrix2(&D_801E91F0, &m0);
    matrix_rot_z(&m2, c->rz);
    MulMatrix2(&m0, &m2);
    obj_set_matrix(SCRATCH_MATRIX, &c->pos, &m2);
    D_1F800000 = model_draw(D_1F800000, SCRATCH_ENV, lod->l[0] < D_80173318 ? lod->l[0] : 1, 0);
    obj_set_matrix(SCRATCH_MATRIX, &c->pos, &m2);
    D_1F800000 = model_draw(D_1F800000, SCRATCH_ENV, lod->l[1] < D_80173318 ? lod->l[1] : 1, 0);
    matrix_rot_z(&m1, c->rz / 2);
    MulMatrix2(&m0, &m1);
    matrix_rot_x(&m4, c->wheel);
    MulMatrix2(&m1, &m4);
    pos = c->pos;
    pos.vy += 10;
    obj_set_matrix(SCRATCH_MATRIX, &pos, &m4);
    D_1F800000 = model_draw(D_1F800000, SCRATCH_ENV, lod->l[2] < D_80173318 ? lod->l[2] : 1, 0);
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = D_80059230[c->model].len / 2;
    psyq_8004315C(&m3, &sv, &pos);
    pos.vx += c->pos.vx;
    pos.vy += 10 + c->pos.vy;
    pos.vz += c->pos.vz;
    obj_set_matrix(SCRATCH_MATRIX, &pos, &m4);
    D_1F800000 = model_draw(D_1F800000, SCRATCH_ENV, lod->l[2] < D_80173318 ? lod->l[2] : 1, 0);
}
