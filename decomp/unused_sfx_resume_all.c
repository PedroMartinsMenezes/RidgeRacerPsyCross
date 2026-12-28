/* 0x8003B040: Sound (unused): puts back the pitch of every voice frozen by unused_sfx_pause_all, D_800772FC = 0 */
/* From rr-decomp src/fn/func_8003B040.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
extern Snd D_801D7670[]; extern s16 D_801D34F0, D_800772FC;
void SsUtChangePitch(s32, s32, s32, s32, s32, s32, s32);
void unused_sfx_resume_all(void) {
    s32 i;
    if (D_800772FC) {
        D_800772FC = 0;
        for (i = 0; i < 24; i++) {
            if (D_801D7670[i].a) {
                SsUtChangePitch(i, D_801D34F0, D_801D7670[i].b, D_801D7670[i].d >> 7, D_801D7670[i].d & 0x7F, D_801D7670[i].e >> 7, D_801D7670[i].e & 0x7F);
            }
        }
    }
}
