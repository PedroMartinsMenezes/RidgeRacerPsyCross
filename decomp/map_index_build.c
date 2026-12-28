/* 0x800125B4: Disc: (MAP.RRM data) the track's cell table D_801D35F0 (0x20 bytes per cell): for each cell three counts and pointers into the 0x28-byte polygon records that follow the header (disc_load_game_files) */
/* From rr-decomp src/fn/func_800125B4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[40]; } Poly;      /* track polygon record, 0x28 bytes */
typedef struct {
    GPTR(Poly) p0;                      /* the cell's three polygon lists */
    GPTR(Poly) p1;
    GPTR(Poly) p2;
    u16 n0, n1, n2;
    u8  _12[0x20 - 0x12];
} Cell;
extern Cell D_801D35F0[];

/* MAP.RRM: a count, then 4 halfwords per cell, then the polygon records */
s32 map_index_build(u16 *map) {
    s32 unused;
    Cell *c = D_801D35F0;
    s32 n = map[0];
    s16 *q = (s16 *)(map + 2);
    Poly *a = (Poly *)(q + n * 4);
    s32 i;
    for (i = 0; i < n; i++, q += 4, c++) {
        c->n0 = q[0]; c->p0 = a; a += q[0];
        c->n1 = q[1]; c->p1 = a; a += q[1];
        c->n2 = q[2]; c->p2 = a; a += q[2];
    }
    return n;
}
