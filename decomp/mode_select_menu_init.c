/* -O0 */
/* 0x8003C424: Menu: the mode select menu's start (screen 0x11 of the table at 0x80070EA4; mode_select_menu is screen 0x12, music_select_update's OK leads here): display off, gfx_init(0, 0, 0), texture bank mode 2 (tex_bank_set(-1)), race_setup_lights, obj_draw_setup(3), frame counter and menu state (D_801D7E60, D_801D7EB8, D_8007C200) cleared, then screen 0x12 */
/* From rr-decomp src/fn/func_8003C424.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_80173310; extern s32 D_801D7E60, D_801D7EB8, D_8007C200; extern s16 D_801D34F8;
void SetDispMask(s32); void gfx_init(s32, s32, s32); void tex_bank_set(s32); void race_setup_lights(void); void obj_draw_setup(s32);
void mode_select_menu_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    tex_bank_set(-1);
    race_setup_lights();
    obj_draw_setup(3);
    D_80173310 = 0;
    D_801D7E60 = 0;
    D_801D7EB8 = 0;
    D_8007C200 = 0;
    D_801D34F8 = 0x12;
}
