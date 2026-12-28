/* 0x8001602C: Scenery: a 24-byte object list (model, position, heading; ends < 0) drawn with model_draw when its map cell is visible */
/* From rr-decomp src/fn/func_8001602C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "game.h"

void matrix_rot_y(MATRIX *m, int a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, long *pos, MATRIX *m);
unsigned long model_draw(unsigned long p, void *env, int n, long arg);

#define SCRATCH_ENV     GADDR(void *, 0x1F800038)
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

/* a scenery list (ends with model < 0): each object in a visible cell, turned by its heading */
void scenery_list_draw(Obj *o) {
    MATRIX m;
    int n;
    while (o->model >= 0) {
        if (D_801D82D8[(o->z + 0x400) / 2048] & (1 << ((o->x + 0x400) / 2048))) {
            matrix_rot_y(&m, o->rot);
            MulMatrix2(&D_801E91F0, &m);
            obj_set_matrix(SCRATCH_MATRIX, &o->x, &m);
            n = o->model;
            if (n >= D_80173318) {
                n = 1;
            }
            D_1F800000 = model_draw(D_1F800000, SCRATCH_ENV, n, o->arg);
        }
        o++;
    }
}
