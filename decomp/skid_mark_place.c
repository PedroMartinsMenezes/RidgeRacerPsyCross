/* 0x80016368: Objects (guessed: an object the player car carries along): (car) called from car_update (@8001C930); while the car is at or before the object's x (moving towards smaller x) and past z 0x9998, the object D_80072F60 (x, y, z, w; it starts at (0x8500, 0, 0x99B0)) takes the car's position at height 0 and the heading 0x400 - the car's (D_80072F6C). world_objects_draw draws it on its own with model_draw_fog, model 1 (250 once the model count D_80173318 passes 250), stood up by a quarter turn about x */
/* From rr-decomp src/fn/func_80016368.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s32 x, y, z, w; } V4;
typedef struct {
    u8  _00[0x10];
    V4  pos;                /* +0x10: x, y, z, w */
    s32 _20;
    s32 heading;            /* +0x24 */
} Car;

extern V4 D_80072F60;       /* the skid mark: x, y, z, w = heading */

void skid_mark_place(Car *car) {
    if (D_80072F60.x >= car->pos.x && car->pos.z > 0x9998) {
        D_80072F60 = car->pos;
        D_80072F60.y = 0;
        D_80072F60.w = 0x400 - car->heading;
    }
}
