/* 0x8002CDBC: Camera: on time over (race phase 5 / 6) the fixed camera D_801E90D0 = the player's position, 0x3C higher */
/* From rr-decomp src/fn/func_8002CDBC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z, w; } V4;
extern V4 D_8007C268, D_801E90D0;
void camera_time_over_set(void) {
    D_801E90D0 = D_8007C268;
    D_801E90D0.y -= 60;
}
