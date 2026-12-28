/* 0x8003A258: CD-DA: the music volume step D_801E9098 (table 0x800750E4) into cd_mix_store and cd_mix_set (from cd_music_play_tick) */
/* From rr-decomp src/fn/func_8003A258.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s16 D_800750E4[];    /* CD volume per setting */
extern s32 D_801E9098;      /* the setting */
void cd_mix_store(s16 ll, s32 lr, s16 rr, s32 rl);
void cd_mix_set(s16 ll, s32 lr, s16 rr, s32 rl);

void cd_music_apply_volume(void) {
    s16 v;
    s16 v2;

    v = D_800750E4[D_801E9098];
    cd_mix_store(v, 0, v, 0);
    v2 = D_800750E4[D_801E9098];
    cd_mix_set(v2, 0, v2, 0);
}
