/* 0x8002EBF0: Rendering: the lighting of the button configuration screen's 3D controller: SetColorMatrix(D_80074368), SetLightMatrix(D_80074388) (also copied to D_80173448), back colour (32, 32, 32), far colour (0, 0, 0), SetFogFar(20000, 320) */
/* From rr-decomp src/fn/func_8002EBF0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
extern s32 D_80074368[]; extern MATRIX D_80074388, D_80173448;
void SetColorMatrix(void *); void SetLightMatrix(void *); void SetBackColor(s32, s32, s32); void SetFarColor(s32, s32, s32); void SetFogFar(s32, s32);
void key_config_lights(void) {
    SetColorMatrix(D_80074368);
    SetLightMatrix(&D_80074388);
    D_80173448 = D_80074388;
    SetBackColor(32, 32, 32);
    SetFarColor(0, 0, 0);
    SetFogFar(20000, 320);
}
