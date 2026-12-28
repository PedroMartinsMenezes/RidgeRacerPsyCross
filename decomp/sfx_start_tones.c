/* 0x8003AAD8: Sound: SsUtKeyOn of every tone of program id (count D_80075396[id]), note 0x3C; returns -1 */
/* From rr-decomp src/fn/func_8003AAD8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
typedef struct { s16 a, b; s32 c, d; } Tone;
extern Snd D_801D7670[]; extern Tone D_80075100[]; extern s16 D_801D34F0, D_80075396[];
s16 SsUtKeyOn(s32, s32, s32, s32, s32, s32, s32);
s32 sfx_start_tones(s16 n) {
    s16 i, v;
    for (i = 0; i < D_80075396[n]; i++) {
        v = SsUtKeyOn(D_801D34F0, n, i, 0x3C, 0, D_80075100[n].a, D_80075100[n].b);
        if (v >= 0) {
            D_801D7670[v].b = n;
            D_801D7670[v].c = i;
            D_801D7670[v].e = 0x1E00;
            D_801D7670[v].d = 0x1E00;
            D_801D7670[v].a = 1;
        }
    }
    return -1;
}
