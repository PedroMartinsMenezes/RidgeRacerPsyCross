/* 0x8003AF8C: Sound (unused): freezes every playing voice (SsUtChangePitch to note 0) once, D_800772FC = 1 */
/* From rr-decomp src/fn/func_8003AF8C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 on; s16 prog; s16 note; u16 vol; s16 pad; } VoiceSlot;   /* 10 bytes */
extern s16 D_800772FC;
extern s16 D_801D34F0;            /* sound bank / vab id */
extern VoiceSlot D_801D7670[24];
void SsUtChangePitch(s32 voice, s16 vab, s16 prog, s32 tone, s32 note, s32 a5, s32 a6);
void unused_sfx_pause_all(void) {
    s32 i;
    if (D_800772FC == 0) {
        D_800772FC = 1;
        for (i = 0; i < 24; i++) {
            if (D_801D7670[i].on) SsUtChangePitch(i, D_801D34F0, D_801D7670[i].prog, (s16)D_801D7670[i].vol >> 7, D_801D7670[i].vol & 0x7F, 0, 0);
        }
    }
}
