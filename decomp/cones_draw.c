/* 0x80039B78: Objects: draws the cones (model 0xC8, 0x64 on the reverse course) */
/* From rr-decomp src/fn/func_80039B78.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 pos[3]; s32 _C; s32 rx, ry; u8 _18[0x38 - 0x18]; } Cone;
extern s16    D_801733B8;   /* reversed course */
extern Cone   D_801D7F5C[6];
extern s32    D_801D82D8[]; /* visible-cell bitmap, one word per row */
extern MATRIX D_801E91F0;   /* the camera matrix */
extern s32    D_80173318;   /* number of models */
void tunnel_light_set(s32 a);
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, Cone *o, MATRIX *m);
s32  model_draw(s32 cursor, s32 env, s32 model, s32 arg);
void light_set_default(void);

#define SCRATCH_MATRIX  GADDR(void *, 0x1F800060)

void cones_draw(void) {
    MATRIX m1;
    MATRIX m2;
    MATRIX *p2;
    s32 *cursor;
    s32 model = D_801733B8 ? 100 : 200;
    s32 i;
    Cone *o;
    tunnel_light_set(0x100);
    i = 0; p2 = &m2; cursor = GADDR(s32 *, 0x1F800000); o = D_801D7F5C;
loop:
    {
        if (D_801D82D8[(o->pos[2] + 0x400) / 2048] & (1 << ((o->pos[0] + 0x400) / 2048))) {
            matrix_rot_x(&m1, o->rx);
            matrix_rot_y(p2, o->ry);
            MulMatrix2(p2, &m1);
            MulMatrix2(&D_801E91F0, &m1);
            obj_set_matrix(SCRATCH_MATRIX, o, &m1);
            *cursor = model_draw(*cursor, 0x1F800038, (model < D_80173318) ? model : 1, 0);
        }
    }
    i++; o++;
    if (i < 6) goto loop;
    light_set_default();
}
