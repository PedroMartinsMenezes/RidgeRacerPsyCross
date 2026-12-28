/* -O0 */
/* 0x8003C724: Screen 0x19: course 2 not reversed (old ones kept), race_init, camera mode 3, track points D_8005A44C, sfx_keyoff_all, rivals_init, screen 0x1A (music_select_update), music fade */
/* From rr-decomp src/fn/func_8003C724.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s16 D_8007C210, D_801733B8, D_801D9060, D_801D34F8; extern s32 D_8012D008, D_80173478, D_801D7E80, D_801D7E70;
extern void *D_801733D8; extern u8 D_8005A44C[]; extern s32 D_801E90E0, D_801D7618, D_801732F8, D_801E9210, D_801D77A0, D_801D7610, D_8012D0B8, D_8012D8F0;
void race_init(void); void sfx_keyoff_all(void); void rivals_init(void); void cd_music_set_fade(s32);
void music_select_init(void) {
    D_8012D008 = D_8007C210;
    D_8007C210 = 2;
    D_801D7E80 = D_80173478;
    D_80173478 = D_8007C210;
    D_801D7E70 = D_801733B8;
    D_801733B8 = 0;
    race_init();
    D_801D9060 = 3;
    D_801733D8 = D_8005A44C;
    D_801E90E0 = 0x100;
    D_801D7618 = 0;
    D_801732F8 = 0;
    D_801E9210 = 1;
    sfx_keyoff_all();
    D_801D34F8 = 0x1A;
    rivals_init();
    D_801D77A0 = 1;
    D_801D7610 = 0;
    D_8012D0B8 = 0x1E;
    D_8012D8F0 = 2;
    cd_music_set_fade(-0x80);
}
