/* 0x8003F3D4: Screen 0x25: the ending: gfx_init, race_lights_setup, course_env_setup(4), fog, texture bank, the camera path 0x8007565C (D_8012CF98, 0x44-byte keys), 20 fps pacing (D_8012CDB8 = 0x180), music, screen 0x26 */
/* From rr-decomp src/fn/func_8003F3D4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s16 D_801D9060, D_8007C210, D_8012CDB8, D_801D34F8; extern u16 D_80173310;
extern s32 D_8007565C[]; extern s32 *D_8012CF98; extern s32 D_801733C8, D_8012CFA0;
void SetDispMask(s32); void gfx_init(s32, s32, s32); void race_lights_setup(void); void course_env_setup(s32);
void SetFogFar(s32, s32); void obj_draw_setup(s32); void tex_bank_set(s32); void cd_music_play(void); void cd_music_set_fade(s32);
void ending_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    D_801D9060 = 3;
    race_lights_setup();
    course_env_setup(4);
    SetFogFar(3000, 320);
    obj_draw_setup(5);
    tex_bank_set(D_8007C210 < 3 ? 0xA700 : 0x11700);
    D_8012CF98 = D_8007565C;
    D_8012CDB8 = 0x180;
    D_80173310 = 0;
    D_801D34F8 = 0x26;
    D_801733C8 = D_8007565C[0] << 8;
    cd_music_play();
    cd_music_set_fade(0x7F);
    D_8012CFA0 = 0;
}
