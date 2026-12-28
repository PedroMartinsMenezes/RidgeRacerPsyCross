/* 0x8003A9D8: Sound: SsUtKeyOn of program id (note 0x3C) and arms a second copy 3 frames later (state 2, D_8012D018 / D_8012D000, played by sfx_delayed_update) */
/* From rr-decomp src/fn/func_8003A9D8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
typedef struct { s16 a, b; s32 c, d; } Tone;
extern Snd D_801D7670[]; extern Tone D_80075100[]; extern s16 D_801D34F0, D_8012D018, D_8012D000;
s16 SsUtKeyOn(s32, s32, s32, s32, s32, s32, s32);
s32 sfx_start_echo(s16 n) {
    s16 v = SsUtKeyOn(D_801D34F0, n, 0, 0x3C, 0, D_80075100[n].a, D_80075100[n].b);
    if (v >= 0) {
        D_801D7670[v].b = n;
        D_801D7670[v].c = 0;
        D_801D7670[v].e = 0x1E00;
        D_801D7670[v].d = 0x1E00;
        D_801D7670[v].a = 2;
        D_8012D018 = v;
        D_8012D000 = 0;
    }
    return v;
}
