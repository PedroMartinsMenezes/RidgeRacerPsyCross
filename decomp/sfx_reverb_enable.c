/* 0x8003B340: Sound: (on) SsUtReverbOn / SsUtReverbOff */
/* From rr-decomp src/fn/func_8003B340.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
void SsUtReverbOn(void); void SsUtReverbOff(void);
void sfx_reverb_enable(s16 on) {
    if (on == 1) SsUtReverbOn();
    else if (on == 0) SsUtReverbOff();
}
