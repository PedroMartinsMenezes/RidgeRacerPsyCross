/* 0x8003AC2C: Sound: SsUtKeyOn of tone 0 of program id (note 0x3C) and, with 2 or more tones (D_80075104), tone 1 with its own volumes; returns the first voice */
/* From rr-decomp src/fn/func_8003AC2C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
/* do { } while (0): loop weights (refs) that give gcc's global-alloc the original's s2..s5 */
#include "common.h"

typedef struct { s16 on, prog, layer, vol_r, vol_l; } Voice;
typedef struct { s16 vol_l, vol_r; } Layer;
typedef struct { s16 vol_l, vol_r, n, _6; GPTR(Layer) more; } Sfx;
extern Voice D_801D7670[];  /* the voices */
extern Sfx   D_80075100[];  /* the sound effects */
extern s16   D_801D34F0;    /* the VAB */
s16 SsUtKeyOn(s32 vab, s32 prog, s32 tone, s32 note, s32 fine, s32 voll, s32 volr);

s32 sfx_start_layered(s16 n) {
    s16 v = SsUtKeyOn(D_801D34F0, n, 0, 0x3C, 0, D_80075100[n].vol_l, D_80075100[n].vol_r);
    s32 k, one;
    s32 unused[2];
    Voice *q;
    Layer *e;
    if (v >= 0) {
        D_801D7670[v].prog = n;
        D_801D7670[v].layer = 0;
        do { do { k = 0x1E00; } while (0); } while (0);
        D_801D7670[v].vol_l = k;
        D_801D7670[v].vol_r = k;
        do { do { one = 1; } while (0); } while (0);
        D_801D7670[v].on = one;
        do { do { q = D_801D7670; } while (0); } while (0);
        if (D_80075100[n].n >= 2) {
            e = D_80075100[n].more;
            v = SsUtKeyOn(D_801D34F0, n, 1, 0x3C, 0, e->vol_l, e->vol_r);
            if (v >= 0) {
                D_801D7670[v].prog = n;
                D_801D7670[v].layer = one;
                q[v].vol_l = k;
                D_801D7670[v].vol_r = k;
                D_801D7670[v].on = one;
            }
        }
    }
    return v;
}
