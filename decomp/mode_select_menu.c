/* -O0 */
/* 0x8003C4B4: Menu: a three-way choice screen (D_801D7E60, left / right); confirm goes to screen 0x17 / 0x15 / 0x19, cancel to screen 6 (D_801D34F8); menu music, mode_select_draw */
/* From rr-decomp src/fn/func_8003C4B4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_801D77D0, D_80173310, D_8007B1E8, D_801D35AE; extern s32 D_801D7E60, D_801D7EB8; extern s16 D_801D34F8;
void menu_music_update(s32); void SetDispMask(s32); void sfx_start(s32); void mode_select_draw(void); void menu_background_draw(s32);
void mode_select_menu(void) {
    s32 old;
    menu_music_update(1);
    if (!D_801D77D0) {
        if (D_80173310++ == 2) SetDispMask(1);
        D_8007B1E8++;
        if (D_801D35AE & 0x90) {
            sfx_start(0x24);
            D_801D34F8 = 6;
        }
        if (D_801D35AE & 0x860) {
            sfx_start(0x2D);
            switch (D_801D7E60) {
            case 0: D_801D34F8 = 0x17; break;
            case 1: D_801D34F8 = 0x15; break;
            case 2: D_801D34F8 = 0x19; break;
            }
        }
        old = D_801D7E60;
        if (D_801D35AE & 0x8000) {
            D_801D7E60 = 0;
            D_801D7EB8 = 0;
        }
        if (D_801D35AE & 0x2000) {
            D_801D7E60 = 1;
            D_801D7EB8 = 1;
        }
        if (D_801D35AE & 0x4000) D_801D7E60 = 2;
        if (D_801D35AE & 0x1000) D_801D7E60 = D_801D7EB8;
        if (old != D_801D7E60) sfx_start(0x1F);
    }
    mode_select_draw();
    menu_background_draw(0xF2);
}
