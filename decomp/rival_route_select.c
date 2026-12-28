/* 0x80025050: Rivals: picks the car's route at the course split (track positions 0x4A00 / 0x9E00, by lap) */
/* From rr-decomp src/fn/func_80025050.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[8];
    s32 dist;               /* +0x08: distance along the track */
    u8  _0C[0x9C - 0x0C];
    s16 laps;               /* +0x9C */
    u8  _9E[0xAA - 0x9E];
    s16 route;              /* +0xAA: 0 main, 1 the branch, 2 to the pits (last lap) */
} Rival;

extern s16 D_8007C210;      /* the course */
extern s16 D_801D77B8;      /* driving direction */
extern s32 D_801E90E0;      /* track length (in 0x100 units) */

#define TRACKPOS(r) ((((D_801E90E0 << 0x10) + (r)->dist) % (D_801E90E0 << 8)) & ~0xFF)

void rival_route_select(Rival *r) {
    s32 out, in, laps;

    laps = 3;
    if (D_8007C210 == 1) {
        laps = 2;
    }
    in = 0x4A00;
    if (D_801D77B8 == 0) {
        out = 0x1600;
        if (r->route == 0) {
            if (TRACKPOS(r) == in && r->laps >= laps) {
                r->route = 2;
            } else if (TRACKPOS(r) == in) {
                r->route = 1;
            }
        } else if (r->route > 0 && TRACKPOS(r) == out) {
            r->route = 0;
        }
    } else if (in = 0x9E00, D_801D77B8 == 1) {
        out = 0xBD00;
        if (D_8007C210 >= 3) {
            in = 0x10E00;
            out = 0x12D00;
        }
        if (r->route == 0) {
            if (TRACKPOS(r) == in && r->laps >= laps) {
                r->route = 2;
            } else if (TRACKPOS(r) == in) {
                r->route = 1;
            }
        } else if (r->route > 0 && TRACKPOS(r) == out) {
            r->route = 0;
        }
    }
}
