/* 0x8003A958: Sound: (id 0..0x39) unless sound is off (D_800772FC): id < 0x11 sfx_start_echo, 0x11..0x1E sfx_start_tones, else sfx_start_layered; returns the voice */
/* From rr-decomp src/fn/func_8003A958.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s16 D_800772FC;      /* sound off */
s16 sfx_start_echo(s16 n);
s16 sfx_start_layered(s16 n);
s16 sfx_start_tones(s16 n);

/* the sound effect n (0..0x39) by its kind; the voice */
s16 sfx_start(s16 n) {
    if (D_800772FC != 0) V0_RETURN(D_800772FC);
    if (n >= 0x3A) V0_RETURN(0);
    if (n < 0x11) return sfx_start_echo(n);
    if (n < 0x1F) return sfx_start_tones(n);
    return sfx_start_layered(n);

}
