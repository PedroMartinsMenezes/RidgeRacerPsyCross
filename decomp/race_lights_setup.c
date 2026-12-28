/* 0x80013494: Rendering: the race's lighting: the colour and light matrices from D_80071D24 / D_80071D44 (kept at D_8012D090 / D_8007C218), back colour (32, 32, 32), far colour 0, SetFogFar(10000, 320), or 3000 on the extended course or with flag 0x400 of D_8012D020 */
/* From rr-decomp src/fn/func_80013494.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
extern MATRIX D_8012D090, D_80071D24, D_8007C218, D_80071D44; extern s16 D_801733B8; extern s32 D_8012D020;
void SetColorMatrix(MATRIX *); void SetLightMatrix(MATRIX *); void SetBackColor(s32, s32, s32); void SetFarColor(s32, s32, s32); void SetFogFar(s32, s32);
void race_lights_setup(void) {
    D_8012D090 = D_80071D24;
    D_8007C218 = D_80071D44;
    SetColorMatrix(&D_8012D090);
    SetLightMatrix(&D_8007C218);
    SetBackColor(32, 32, 32);
    SetFarColor(0, 0, 0);
    SetFogFar((D_801733B8 == 0 && !(D_8012D020 & 0x400)) ? 10000 : 3000, 320);
}
