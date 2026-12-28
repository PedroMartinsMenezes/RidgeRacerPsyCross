/* 0x80024E7C: Rivals: (car, index) cars 0..4 at track position 0x27xx of the lap, the others once +0x88 passes 70% of +0xF8 (speed against its maximum): sets +0x9A = -1 and +0xA2 = 0 */
/* From rr-decomp src/fn/func_80024E7C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[8];
    s32 dist;               /* +0x08: distance along the track */
    u8  _0C[0x88 - 0x0C];
    s32 x88;                /* +0x88 */
    u8  _8C[0x9A - 0x8C];
    s16 state;              /* +0x9A */
    u8  _9C[0xA2 - 0x9C];
    s16 hA2;                /* +0xA2 */
    u8  _A4[0xF8 - 0xA4];
    s32 xF8;                /* +0xF8 */
} Rival;

extern s32 D_801E90E0;      /* track length (in 0x100 units) */

void rival_demo_stop_check(Rival *r, s16 n) {
    if (n < 5) {
        if ((((s32)((D_801E90E0 << 0x10) + r->dist) % (s32)(D_801E90E0 << 8)) & ~0xFF) != 0x2700) {
            return;
        }
    } else {
        if ((s32)(r->xF8 * 7) / 10 >= r->x88) {
            return;
        }
    }
    r->state = -1;
    r->hA2 = 0;
}
