/* 0x80015BC4: Track: 1 when map cell (s0, s1) is in zone g or a neighbouring zone (mod the course's zone count 0x80072A30) */
/* From rr-decomp src/fn/func_80015BC4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    s32       nzones;
    GPTR(u8)  map;          /* one character per cell: 0..9, a..z */
} CourseZones;

extern CourseZones D_80072A30[];
extern s32 D_801E9210;      /* the course */

/* 1 when the cell's zone is the zone given or one next to it */
s32 map_cell_zone_near(s32 x, s32 z, s32 zone) {
    s32 c = D_80072A30[D_801E9210].map[z * 34 - (x -= 31)];
    s32 near;
    if ((u32)(c - 'a') < 26) {
        c -= 'a' - 10;
    } else if ((u32)(c - '0') < 10) {
        c -= '0';
    }
    near = 0;
    if (c == zone
        || (c + 1) % D_80072A30[D_801E9210].nzones == zone
        || c == (zone + 1) % D_80072A30[D_801E9210].nzones) {
        near = 1;
    }
    return near;
}
