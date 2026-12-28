/* 0x8003B118: Sound: (voice, pitch = note << 7 | fine) SsUtChangePitch from the voice's current pitch, kept in the voice table (+8) */
/* From rr-decomp src/fn/func_8003B118.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
extern Snd D_801D7670[]; extern s16 D_801D34F0, D_800772FC;
void SsUtChangePitch(s32, s32, s32, s32, s32, s32, s32);
void sfx_set_pitch(s16 i, s16 v) {
    if (D_800772FC == 0 && (u16)i < 24 && D_801D7670[i].a) {
        SsUtChangePitch(i, D_801D34F0, D_801D7670[i].b, D_801D7670[i].d >> 7, D_801D7670[i].d & 0x7F, v >> 7, v & 0x7F);
        D_801D7670[i].e = v;
    }
}
