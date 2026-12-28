/* 0x800241BC: Rivals: the spin angle +0xBC wrapped and decayed by 12/13 */
/* From rr-decomp src/fn/func_800241BC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[0xBC];
    s32 spin;               /* +0xBC: spin angle (0x1000 = one turn) */
} Rival;

void rival_spin_decay(Rival *r) {
    if (r->spin >= 0x800) {
        r->spin -= 0x1000;
    } else if (r->spin < -0x800) {
        r->spin += 0x1000;
    }
    r->spin = r->spin * 12 / 13;
}
