/* 0x80032F08: Car: (car, dx, dz) a push for 30 frames (D_801E9180, D_8012D078), applied by car_push_update */
/* From rr-decomp src/fn/func_80032F08.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "m2c_macros.h"
M2C_UNK car_push_update();                            /* extern */
extern s32 D_8012D078;
extern s32 D_801D7E78;
extern s32 D_801E9180;
extern s32 D_801E9188;

void car_push_start(s32 arg0, s32 arg1, s32 arg2) {
    D_801D7E78 = 1;
    D_8012D078 = 0x1E;
    D_801E9180 = arg1;
    D_801E9188 = arg2;
    car_push_update(arg0);
}
