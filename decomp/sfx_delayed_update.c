/* 0x8003A748: Sound, each frame (main loop @80012460): SsSeqCalledTbyT, then the echo copy armed by sfx_start_echo (D_8012D018, in the 10-byte voice table D_801D7670 (+0 state 2 pending / 1 playing, +2 prog, +4 tone, +6 note << 7 | fine) is keyed on with SsUtKeyOn once the counter D_8012D000 reaches 3; the voice it gets takes a copy of the slot (D_8012D01A); volumes per program from D_80075100 (12-byte entries) - 0x32) */
/* From rr-decomp src/fn/func_8003A748.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 a, b, c, d, e; } Snd;
typedef struct { s16 a, b; s32 c, d; } Tone;
extern Snd D_801D7670[]; extern Tone D_80075100[]; extern s16 D_801D34F0, D_8012D018[], D_8012D000;
void SsSeqCalledTbyT(void); s16 SsUtKeyOn(s32, s32, s32, s32, s32, s32, s32);
void sfx_delayed_update(void) {
    s16 v;
    s32 i;
    s16 t;
    SsSeqCalledTbyT();
    i = D_8012D018[0];
    if (D_801D7670[i].a == 2 && ++D_8012D000 >= 3) {
        v = SsUtKeyOn(D_801D34F0, D_801D7670[i].b, D_801D7670[i].c, D_801D7670[i].d >> 7, D_801D7670[i].d & 0x7F,
                          D_80075100[D_801D7670[i].b].a - 50, D_80075100[D_801D7670[i].b].b - 50);
        if (v >= 0) {
            D_801D7670[v].b = D_801D7670[i].b;
            D_801D7670[v].c = D_801D7670[i].c;
            D_801D7670[v].d = D_801D7670[i].d;
            t = D_801D7670[i].e;
            D_801D7670[v].a = 1;
            D_801D7670[v].e = t;
            D_8012D018[1] = v;
        }
        D_801D7670[i].a = 1;
    }
}
