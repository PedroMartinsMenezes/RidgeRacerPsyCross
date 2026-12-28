/* 0x80032E30: Car: the push (car_push_start) moves the car by 1/8 each frame, decaying by 7/8 */
/* From rr-decomp src/fn/func_80032E30.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z; } VEC3;
extern s32 D_8012D078;    /* shake timer */
extern s32 D_801D7E78;    /* shake active */
extern VEC3 D_801E9180;   /* shake offset (decays by 7/8 each frame) */
void car_push_update(s32 *pos) {
    if (D_801D7E78 != 0) {
        if (--D_8012D078 <= 0) D_801D7E78 = 0;
        pos[4] += D_801E9180.x / 8;
        pos[6] += D_801E9180.z / 8;
        D_801E9180.x = D_801E9180.x * 7 / 8;
        D_801E9180.z = D_801E9180.z * 7 / 8;
    }
}
