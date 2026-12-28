/* 0x8001613C: Scenery: a 24-byte object list drawn with model_draw_fog (visible cells only) */
/* From rr-decomp src/fn/func_8001613C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "game.h"

void matrix_rot_y(MATRIX *m, int a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, long *pos, MATRIX *m);
unsigned long model_draw_fog(unsigned long p, void *env, int n, long arg);

#define SCRATCH_ENV     GADDR(void *, 0x1F800038)
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

/* scenery_list_draw with depth cueing */
void scenery_list_draw_fog(Obj *o) {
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
            D_1F800000 = model_draw_fog(D_1F800000, SCRATCH_ENV, n, o->arg);
        }
        o++;
    }
}
