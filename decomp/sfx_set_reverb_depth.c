/* 0x8003B2E4: Sound: SsUtSetReverbDepth(left, right) clamped to 0..127 */
/* From rr-decomp src/fn/func_8003B2E4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
void SsUtSetReverbDepth(s16 l, s16 r);
void sfx_set_reverb_depth(s16 l, s16 r) {
    if (l >= 0x80) l = 0x7F;
    if (r >= 0x80) r = 0x7F;
    SsUtSetReverbDepth(l, r);
}
