/* 0x8003B1EC: Sound: (voice, left, right) SsUtSetVVol, unless sound is off (D_800772FC) or the voice (< 24) is free in the voice table D_801D7670 */
/* From rr-decomp src/fn/func_8003B1EC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s16 on; s16 prog; s16 note; s16 vol; s16 pad; } Voice;
extern s16   D_800772FC;    /* sound off */
extern Voice D_801D7670[24];
s16 SsUtSetVVol(s16 voice, s16 l, s16 r);

s16 sfx_set_volume(s16 v, s16 l, s16 r) {
    if (D_800772FC == 0 && (u16)v < 24 && D_801D7670[v].on) {
        return SsUtSetVVol(v, l, r);
    }
    /* $v0: D_800772FC when sound is off, else the 0 of the failed test */
    V0_RETURN(D_800772FC);
}
