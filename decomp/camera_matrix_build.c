/* 0x800186C8: Camera: rotation matrix at 0x801E91F0 = Ry(heading) * Rx(pitch) * Rz(roll) of the camera at 0x801D9068 (MulMatrix2), SetRotMatrix; also packs the camera to 0x8007B1BC..C4 */
/* From rr-decomp src/fn/func_800186C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern s32 D_8007B1BC;      /* x | pitch << 16 */
extern s32 D_8007B1C0;      /* y | heading << 16 */
extern s32 D_8007B1C4;      /* z | roll << 16 */
extern u16 D_801D9068;      /* camera x, y, z (low halves) */
extern u16 D_801D906C;
extern u16 D_801D9070;
extern s32 D_801D9078;      /* camera pitch, heading, roll */
extern s32 D_801D907C;
extern s32 D_801D9080;
extern MATRIX D_801E91F0;   /* the camera matrix */
void matrix_rot_z(MATRIX *m, s32 a);
void matrix_rot_y(MATRIX *m, s32 a, s32 a2, s32 a3);
void matrix_rot_x(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void SetRotMatrix(MATRIX *m);

/* the camera matrix Rz(roll) Rx(pitch) Ry(heading), set as the GTE rotation */
void camera_matrix_build(void) {
    MATRIX m;
    s32 y;
    s32 z;

    D_8007B1BC = D_801D9068 | (D_801D9078 << 0x10);
    y = D_801D906C | (D_801D907C << 0x10);
    D_8007B1C0 = y;
    z = D_801D9070 | (D_801D9080 << 0x10);
    D_8007B1C4 = z;
    matrix_rot_y(&D_801E91F0, D_801D907C, y, z);
    matrix_rot_x(&m, D_801D9078);
    MulMatrix2(&m, &D_801E91F0);
    matrix_rot_z(&m, D_801D9080);
    MulMatrix2(&m, &D_801E91F0);
    SetRotMatrix(&D_801E91F0);
}
