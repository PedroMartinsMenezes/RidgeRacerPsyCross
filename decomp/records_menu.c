/* 0x8003ECA0: Menu (guessed: the records screen): three choices (D_8007C200), confirm goes to screen 0x11 / 0x20 / ..., cancel to 0x11; records_draw */
/* From rr-decomp src/fn/func_8003ECA0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_80173310, D_801D77D0, D_801D35AE[]; extern s16 D_801D34F8; extern s32 D_8007C200;
void SetDispMask(s32); void sfx_start(s32); void records_draw(s32); void menu_background_draw(s32);
void records_menu(void) {
    if (D_80173310 == 2) SetDispMask(1);
    if (!D_801D77D0) {
        D_80173310++;
        if (D_801D35AE[0] & 0x90) {
            sfx_start(0x24);
            D_801D34F8 = 0x11;
        }
        if (D_801D35AE[0] & 0x860) {
            sfx_start(0x2D);
            switch (D_8007C200) {
            case 0: D_801D34F8 = 0x11; break;
            case 1: D_801D34F8 = 0x1E; break;
            case 2: D_801D34F8 = 0x20; break;
            }
        }
        if ((D_801D35AE[0] & 0x8000) && D_8007C200 > 0) {
            D_8007C200--;
            sfx_start(0x1F);
        }
        if ((D_801D35AE[0] & 0x2000) && D_8007C200 < 2) {
            D_8007C200++;
            sfx_start(0x1F);
        }
    }
    records_draw(1);
    menu_background_draw(0xF3);
}
