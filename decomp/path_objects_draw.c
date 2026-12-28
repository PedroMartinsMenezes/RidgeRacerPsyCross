/* 0x800394C4: Objects: draws up to two path followers (lit) when visible */
/* From rr-decomp src/fn/func_800394C4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 vx, vy, vz; } VECTOR3;
typedef struct { s32 on; s32 _4[3]; VECTOR3 pos; s32 ry; s32 _20[4]; s32 model; } PathObj;
extern PathObj D_801D8128[8];
extern s32     D_801D82D8[];    /* visible-cell bitmap, one word per row */
extern s32     D_80173318;      /* number of models */
extern s16     D_801733B8;      /* reversed course */
extern s32     D_1F800038;      /* the renderers' ordering table pointer (scratchpad) */
extern MATRIX  D_801E91F0;      /* the camera matrix */
void tunnel_light_set(s32 a);
void light_set_default(void);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, VECTOR3 *pos, MATRIX *m);
s32  model_draw(s32 cursor, void *env, s32 model, s32 arg);

#define SCRATCH_CURSOR  (*GADDR(s32 *, 0x1F800000))   /* next free primitive */
#define SCRATCH_ENV     GADDR(void *, 0x1F800038)
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

/* the objects moving along the track: 0 and 1 lit as in a tunnel, 4..7 only on the forward course */
void path_objects_draw(void)
{
    MATRIX m;
    s32 i;
    s32 b;
    PathObj *o = D_801D8128;
    tunnel_light_set(0x100);
    D_1F800038 -= 0x50;
    for (i = 0; i < 4; i++, o++) {
        if (i < 2) {
            if (o->on && (b = D_801D82D8[((o->pos.vz + 0x400) / 2048)] & 1 << ((o->pos.vx + 0x400) / 2048))) {
                matrix_rot_y(&m, o->ry);
                MulMatrix2(&D_801E91F0, &m);
                obj_set_matrix(SCRATCH_MATRIX, &o->pos, &m);
                SCRATCH_CURSOR = model_draw(SCRATCH_CURSOR, SCRATCH_ENV, o->model < D_80173318 ? o->model : 1, 0);
            }
        }
    }
    light_set_default();
    D_1F800038 += 0x50;
    if (D_801733B8 == 0) {
        for (; i < 8; i++, o++) {
            if (o->on && (b = D_801D82D8[((o->pos.vz + 0x400) / 2048)] & 1 << ((o->pos.vx + 0x400) / 2048))) {
                matrix_rot_y(&m, o->ry);
                MulMatrix2(&D_801E91F0, &m);
                obj_set_matrix(SCRATCH_MATRIX, &o->pos, &m);
                SCRATCH_CURSOR = model_draw(SCRATCH_CURSOR, SCRATCH_ENV, o->model < D_80173318 ? o->model : 1, 0);
            }
        }
    }
}
