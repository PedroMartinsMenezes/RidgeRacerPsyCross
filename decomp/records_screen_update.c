/* 0x8003EB0C: Menu (guessed: the records screen, reached through the screen table): backdrop_camera_update, backdrop_waves_draw(1), frame counters, menu music at frame 30, after 451 frames (15 s) screen 8, a button (D_801D35AE & 0x8F0) leaves to screen 6 with sfx 0x2D and menu_music_demo; then backdrop_draw(1) and records_draw(0) */
/* From rr-decomp src/fn/func_8003EB0C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "m2c_macros.h"
M2C_UNK backdrop_draw(M2C_UNK);                     /* extern */
M2C_UNK menu_music_request(M2C_UNK);                     /* extern */
M2C_UNK menu_music_tick(M2C_UNK);                     /* extern */
M2C_UNK menu_music_demo();                            /* extern */
M2C_UNK backdrop_camera_update();                            /* extern */
M2C_UNK backdrop_waves_draw(M2C_UNK);                     /* extern */
M2C_UNK sfx_start(M2C_UNK);                     /* extern */
M2C_UNK records_draw(M2C_UNK);                     /* extern */
M2C_UNK SetDispMask(M2C_UNK);                     /* extern */
extern u16 D_8007B1E8;
extern s32 D_8012CD30;
extern u16 D_80173310;
extern s16 D_801D34F8;
extern u16 D_801D35AE;
extern s32 D_801D77A8;
extern u16 D_801D77D0;

void records_screen_update(void) {
    if (D_8012CD30 < 0x33) {
        menu_music_tick(0);
    }
    backdrop_camera_update();
    backdrop_waves_draw(1);
    if (D_80173310 == 2) {
        SetDispMask(1);
    }
    if (D_801D77D0 == 0) {
        D_80173310 += 1;
        D_801D77A8 += 1;
        D_8007B1E8 += 1;
        if ((D_80173310 == 0x1E) && (D_8012CD30 >= 0x33)) {
            menu_music_request(8);
            D_8012CD30 = 1;
        }
        if ((u16) D_80173310 >= 0x1C3U) {
            D_801D34F8 = 8;
        }
        if (D_801D35AE & 0x8F0) {
            sfx_start(0x2D);
            D_801D34F8 = 6;
            menu_music_demo();
        }
    }
    backdrop_draw(1);
    records_draw(0);
}
