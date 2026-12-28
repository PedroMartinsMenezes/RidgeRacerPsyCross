/* 0x80012B90: Render: obj_set_matrix_fine then model_draw_shadow of a model id */
/* From rr-decomp src/fn/func_80012B90.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s32 D_80173318;      /* number of models in OBJ.RRO */
void obj_set_matrix_fine(void *env, void *pos, void *m);
s32  model_draw_shadow(s32 cursor, void *env, s32 model, s32 arg);

#define SCRATCH_CURSOR  (*GADDR(s32 *, 0x1F800000))   /* next free primitive */
#define SCRATCH_ENV     GADDR(void *, 0x1F800038)
#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

void model_draw_shadow_at(void *pos, void *m, s32 model, s32 arg) {
    obj_set_matrix_fine(SCRATCH_MATRIX, pos, m);
    SCRATCH_CURSOR = model_draw_shadow(SCRATCH_CURSOR, SCRATCH_ENV, model >= D_80173318 ? 1 : model, arg);

}
