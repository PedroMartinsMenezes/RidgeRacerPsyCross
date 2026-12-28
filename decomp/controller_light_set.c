/* 0x8002ECA4: Menu: SetLightMatrix of the light directions 0x80173448 turned with the controller model */
/* From rr-decomp src/fn/func_8002ECA4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern MATRIX D_80173448;   /* the light directions */
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void SetLightMatrix(MATRIX *m);

void controller_light_set(MATRIX *m) {
    MATRIX light = *m;
    MulMatrix2(&D_80173448, &light);
    SetLightMatrix(&light);
}
