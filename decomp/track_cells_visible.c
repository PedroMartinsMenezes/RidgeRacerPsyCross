/* 0x80012C14: Track: the visible map cells around the camera cell (neighbour offsets 0x8005944C per heading sixteenth, same zone: map_cell_zone_near) -> cell list 0x801D7810 and bitmap 0x801D82D8 (32 rows) */
/* From rr-decomp src/fn/func_80012C14.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 x, y, z, rx, ry, rz; } Camera;
typedef struct { s32 x, y, z, tile; } TileEntry;
extern Camera    D_801D9068;
extern u32       D_801D82D8[32];        /* visible-cell bitmap, one word per row */
extern s16      *D_801D82D0;            /* IDX.HED: the tile of each cell */
extern s8        D_8005944C[16][128][2];/* per heading: the 64 cell offsets in view */
extern TileEntry D_801D7810[64];
extern MATRIX    D_801E91F0;            /* the camera matrix */
s32  map_cell_zone(s32 x, s32 z);
s32  map_cell_zone_near(s32 x, s32 z, s32 zone);
void psyq_8004315C(MATRIX *m, SVECTOR *v, VECTOR *out);   /* ApplyMatrix */

/* visible scenery cells: 64 offsets per heading -> per-row bitmask + ground tile list (see port: drawdist.c) */
void track_cells_visible(void) {
    SVECTOR v;
    VECTOR out;
    s32 dir;
    s32 i, cx, cz, x, z, zone, tile;
    TileEntry *e;

    for (i = 31; i >= 0; i--) D_801D82D8[i] = 0;
    dir = (D_801D9068.rz / 256) & 0xF;
    cx = (D_801D9068.x + 0x400) / 2048;
    cz = (D_801D9068.z + 0x400) / 2048;
    zone = map_cell_zone(cx, cz);
    e = D_801D7810;
    for (i = 0; i < 64; i++, e++) {
        x = cx + D_8005944C[dir][i][0];
        z = cz + D_8005944C[dir][i][1];
        if ((u32)x < 32 && (u32)z < 32 && map_cell_zone_near(x, z, zone)) {
            tile = D_801D82D0[z * 32 + (30 - x)];
            e->tile = tile;
            D_801D82D8[z] |= 1 << x;
            if (tile >= 0) {
                v.vx = (x << 11) - D_801D9068.x;
                v.vy = -D_801D9068.y;
                v.vz = (z << 11) - D_801D9068.z;
                psyq_8004315C(&D_801E91F0, &v, &out);
                e->x = out.vx << 2;
                e->y = out.vy << 2;
                e->z = out.vz << 2;
            }
        } else {
            e->tile = -1;
        }
    }
}
