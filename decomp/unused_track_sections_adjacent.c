/* 0x80015B18: Track (unused): 1 when two section numbers are equal or next to each other, modulo the course's section count D_80072A30[course * 8] */
/* From rr-decomp src/fn/func_80015B18.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s32 nzones; s32 map; } CourseZones;
extern CourseZones D_80072A30[];
extern s32 D_801E9210;      /* the course */

/* 1 when the zones are the same or next to each other (wrapping) */
s32 unused_track_sections_adjacent(s32 a, s32 b) {
    s32 n;
    s32 adjacent;

    adjacent = 0;
    if (a == b
        || (n = D_80072A30[D_801E9210].nzones, (a + 1) % n == b)
        || a == (b + 1) % n) {
        adjacent = 1;
    }
    return adjacent;
}
