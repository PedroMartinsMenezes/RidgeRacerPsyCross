/* 0x80025BFC: Rivals: car_draw(car, 0) of each of the 12 cars of the rival table 0x801E9250 (0x114 bytes each) that is in use and racing (+0x58 == 1) */
/* From rr-decomp src/fn/func_80025BFC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 active; u8 pad[0x56]; s32 state; u8 pad2[0x114 - 0x5C]; } Car;
extern Car D_801E9250[12];
void car_draw(Car *c, s32 a);
void rivals_draw(void) {
    Car *c;
    s32 i;
    for (c = D_801E9250, i = 0; i < 12; i++, c++) {
        if (c->active && c->state == 1) car_draw(c, 0);
    }
}
