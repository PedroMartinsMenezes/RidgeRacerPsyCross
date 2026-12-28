/* 0x800397A4: Objects: 1 when the object is within 0x40 of the player car (x and z) */
/* From rr-decomp src/fn/func_800397A4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s32 _0, x, _8, z; } Cone;
extern s32 D_8007C268;      /* player car x */
extern s32 D_8007C270;      /* player car z */

s32 cone_near_car(Cone *c) {
    return D_8007C268 - 0x40 < c->x && c->x < D_8007C268 + 0x40
        && D_8007C270 - 0x40 < c->z && c->z < D_8007C270 + 0x40;
}
