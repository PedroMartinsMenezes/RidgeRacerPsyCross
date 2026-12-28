/* 0x80015AAC: Track: zone of map cell (s0, s1) from the course grid 0x80072A34 (characters 0-9 a-z, row 34 bytes, index s1*34 + 31 - s0) */
/* From rr-decomp src/fn/func_80015AAC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    s32       nzones;
    GPTR(u8)  map;          /* one character per cell: 0..9, a..z */
} CourseZones;

extern CourseZones D_80072A30[];
extern s32 D_801E9210;      /* the course */

s32 map_cell_zone(s32 x, s32 z) {
    s32 c = D_80072A30[D_801E9210].map[z * 34 - (x -= 31)];
    if ((u32)(c - 'a') < 26) {
        c -= 'a' - 10;
    } else if ((u32)(c - '0') < 10) {
        c -= '0';
    }
    return c;
}
