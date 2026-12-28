/* 0x8003AEC0: Sound: SsUtKeyOff for every one of the 24 voices marked in use in D_801D7670 (10 bytes each), clearing the mark */
/* From rr-decomp src/fn/func_8003AEC0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
extern Snd D_801D7670[]; extern s16 D_801D34F0;
void SsUtKeyOff(s32, s32, s32, s32, s32);
void sfx_keyoff_all(void) {
    s16 i;
    for (i = 0; i < 24; i++) {
        if (D_801D7670[i].a) {
            SsUtKeyOff(i, D_801D34F0, D_801D7670[i].b, D_801D7670[i].c, D_801D7670[i].d >> 7);
            D_801D7670[i].a = 0;
        }
    }
}
