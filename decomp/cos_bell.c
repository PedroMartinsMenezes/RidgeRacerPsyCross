/* 0x8002BB50: Math: (1 + cos(x / 2)) / 2 for |x| <= 0x1000, else 0: a 0..0x1000 bump */
/* From rr-decomp src/fn/func_8002BB50.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
s32 rcos(s32);   /* rcos */
/* smooth 0..0x1000 bump for angles within +-0x1000 */
s32 cos_bell(s32 a) {
    if ((u32)(a + 0x1000) > 0x2000) return 0;
    return (rcos(a / 2) + 0x1000) / 2;
}
