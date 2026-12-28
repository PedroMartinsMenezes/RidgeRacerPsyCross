/* 0x8001D120: Menu: the title screen (screen 3): menu_music_tick, backdrop_camera_update, backdrop_waves_draw (colour by the D_8012CD78 debug toggle); after 511 frames without input screen 8 (the demo replay); a button (D_801D35AE & 0x860) leaves to screen 6 with sfx 0x2D, menu_music_demo and cheat_title_shortcuts; up / down move D_80077144; cheat_code_check each frame (D_801D77D0 clear); backdrop_draw(0), title_screen_draw */
/* From rr-decomp src/fn/func_8001D120.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_80173310, D_801D77D0, D_8007B1E8, D_801D35AA, D_801D35AE; extern s16 D_801D34F8;
extern s32 D_8012CD78, D_801D77A8, D_8012D010, D_80077144, D_80077148;
void menu_music_tick(s32); void backdrop_camera_update(void); void backdrop_waves_draw(s32); void SetDispMask(s32); void sfx_start(s32);
void menu_music_demo(void); void cheat_title_shortcuts(void); void cheat_code_check(void); void backdrop_draw(s32); void title_screen_draw(void);
void title_screen_update(void) {
    menu_music_tick(0);
    backdrop_camera_update();
    backdrop_waves_draw(D_8012CD78);
    if (D_80173310 == 2) SetDispMask(1);
    if (!D_801D77D0) {
        D_801D77A8++;
        D_8007B1E8++;
        D_80173310++;
        D_8012D010++;
        if (D_801D35AA) D_8012D010 = 0;
        if (D_8012D010 >= 0x1FF) D_801D34F8 = 8;
        if (D_801D35AE & 0x860) {
            sfx_start(0x2D);
            D_801D34F8 = 6;
            menu_music_demo();
            cheat_title_shortcuts();
        }
        if (D_801D35AE & 0x8000) {
            if (D_80077144 > 0) D_80077144--;
        } else if ((D_801D35AE & 0x2000) && D_80077144 < D_80077148 - 1) {
            D_80077144++;
        }
        cheat_code_check();
    }
    backdrop_draw(0);
    title_screen_draw();
}
