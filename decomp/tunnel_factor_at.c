/* 0x80012EF0: Track: 0..256 inside the tunnel ranges (D_801D9030..D_8012D8E0, D_801D9040..D_8012D8E8) with 0x100-long ramps, for a track position */
/* From rr-decomp src/fn/func_80012EF0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s32 D_801E90E0;      /* track length (in 0x100 units) */
extern s32 D_8012D8E0, D_801D9030;  /* tunnel 1: end, start */
extern s32 D_8012D8E8, D_801D9040;  /* tunnel 2 */

/* 0..0x100: how deep into a tunnel the track position a is (ramps over 0x100 at both ends) */
s32 tunnel_factor_at(s32 a) {
    s32 m = D_801E90E0;
    s32 x;
    a += m << 16;
    x = a % (m << 8);
    if (x < D_8012D8E0 && D_801D9030 < x) {
        if (D_8012D8E0 - 0x100 < x) return D_8012D8E0 - x;
        if (x < D_801D9030 + 0x100) return x - D_801D9030;
        return 0x100;
    }
    if (x < D_8012D8E8 && D_801D9040 < x) {
        if (D_8012D8E8 - 0x100 < x) return D_8012D8E8 - x;
        if (x < D_801D9040 + 0x100) return x - D_801D9040;
        return 0x100;
    }
    V0_RETURN(0);           /* $v0: the 0 of the failed comparison */
}
