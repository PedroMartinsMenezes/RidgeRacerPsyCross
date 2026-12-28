/* 0x8003A678: Sound: (VH, VB) SsSetTableSize, SsSetTickMode, opens the VAB (header, then SsVabTransBody), SsSetMVol 0x3FFF, the 24 voice states D_801D7670 cleared; -1 on failure */
/* From rr-decomp src/fn/func_8003A678.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
extern Snd D_801D7670[]; extern s16 D_801D34F0; extern u8 D_8012CDF0[];
void SsSetTableSize(void *, s32, s32); void SsSetTickMode(s32); void psyq_8004DC34(void);
s16 psyq_8004BA7C(s32, s32); s16 SsVabTransBody(s32, s16); void SsVabTransCompleted(s32); void SsSetMVol(s32, s32);
s32 sound_vab_open(s32 a, s32 b) {
    s32 i;
    SsSetTableSize(D_8012CDF0, 1, 1);
    SsSetTickMode(0x1000);
    psyq_8004DC34();
    if ((D_801D34F0 = psyq_8004BA7C(a, -1)) == -1) return -1;
    if ((D_801D34F0 = SsVabTransBody(b, D_801D34F0)) == -1) return -1;
    SsVabTransCompleted(1);
    SsSetMVol(0x3FFF, 0x3FFF);
    for (i = 0; i < 24; i++) D_801D7670[i].a = 0;
    return 0;
}
