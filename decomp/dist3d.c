/* 0x8002BAE0: Math: 3D distance of two points (isqrt of the sum of squares, >> 6) */
/* From rr-decomp src/fn/func_8002BAE0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z; } V3;
s32 isqrt(s32);   /* SquareRoot0 */
s32 dist3d(V3 *a, V3 *b) {
    s32 dx = a->x - b->x, dy = a->y - b->y, dz = a->z - b->z;
    return isqrt(dx * dx + dy * dy + dz * dz) >> 6;
}
