/* 0x800397FC: Objects: 1 when the object is within 0x30 of one of the car's 4 corners (0x801733E0) */
/* From rr-decomp src/fn/func_800397FC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z, w; } Box;
typedef struct { s32 _0, x, _8, z; } Pos;
extern Box D_801733E0[];
s32 cone_hits_corner(Pos *p) {
    s32 r = 48;
    Box *b = D_801733E0;
    s32 i;
    for (i = 0; i < 4; i++, b++) {
        if (b->x - r < p->x && p->x < r + b->x &&
            b->z - r < p->z && p->z < r + b->z) return 1;
    }
    return 0;
}
