/* 0x80038968: Objects: draws the helicopter (rotation in X, Z and Y) when its map cell is visible */
/* From rr-decomp src/fn/func_80038968.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {
    GPTR(void) model;       /* the script (D_800747FC: the one landing) */
    s32    _4[4];
    VECTOR pos;             /* +0x14 */
    s32    _24[8];
    s32    ry, rx, rz;      /* +0x44 */
} Heli;

extern Heli   D_801D80A8;
extern s32    D_801D82D8[]; /* visible-cell bitmap, one word per row */
extern s32    D_800747FC[];
extern s32    D_80173318;   /* number of models */
extern s32    D_1F800038;   /* the renderers' ordering table pointer (scratchpad) */
extern u16    D_8007B1E8;   /* frame counter: the rotor */
extern MATRIX D_801E91F0;   /* the camera matrix */
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_z(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, VECTOR *pos, MATRIX *m);
s32  model_draw_fog(s32 cursor, void *env, s32 model, s32 arg);
s32  model_draw(s32 cursor, void *env, s32 model, s32 arg);

#define SCRATCH_CURSOR  (*GADDR(s32 *, 0x1F800000))   /* next free primitive */
#define SCRATCH_ENV     GADDR(void *, 0x1F800038)
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

/* the helicopter (model 0xBC) and its turning rotor (0xBD), in a visible cell */
void heli_draw(void)
{
    MATRIX m1;
    MATRIX m2;
    s32 b;
    Heli *o = &D_801D80A8;
    if (D_801D82D8[(o->pos.vz + 0x400) / 2048] & (b = 1 << ((o->pos.vx + 0x400) / 2048))) {
        if (o->model == D_800747FC) {
            D_1F800038 += 0x60;     /* drawn further back */
        }
        matrix_rot_x(&m1, o->ry - 0x400);
        matrix_rot_z(&m2, o->rz);
        MulMatrix2(&m2, &m1);
        matrix_rot_y(&m2, o->rx);
        MulMatrix2(&m2, &m1);
        MulMatrix2(&D_801E91F0, &m1);
        obj_set_matrix(SCRATCH_MATRIX, &o->pos, &m1);
        SCRATCH_CURSOR = model_draw_fog(SCRATCH_CURSOR, SCRATCH_ENV, D_80173318 > 188 ? 0xBC : 1, 0);
        matrix_rot_z(&m2, D_8007B1E8 * 331);
        MulMatrix2(&m1, &m2);
        obj_set_matrix(SCRATCH_MATRIX, &o->pos, &m2);
        SCRATCH_CURSOR = model_draw(SCRATCH_CURSOR, SCRATCH_ENV, D_80173318 > 189 ? 0xBD : 1, 0);
        if (o->model == D_800747FC) {
            D_1F800038 -= 0x60;
        }
    }
}
