/* 0x8003AE10: Sound: (voice) SsUtKeyOff of the voice's prog / tone / note, and frees its voice-table slot */
/* From rr-decomp src/fn/func_8003AE10.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
extern Snd D_801D7670[]; extern s16 D_801D34F0;
void SsUtKeyOff(s32, s32, s32, s32, s32);
void sfx_stop(s16 i) {
    if ((u16)i < 24 && D_801D7670[i].a) {
        SsUtKeyOff(i, D_801D34F0, D_801D7670[i].b, D_801D7670[i].c, D_801D7670[i].d >> 7);
        D_801D7670[i].a = 0;
    }
}
