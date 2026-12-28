/* 0x8003BA88: Screen 0xD: when the race made a record (course 4, no cheat, time D_801D77C8 within the table's 6th D_8007C4C8): gfx_init, letters AAA, music, screen 0xE; else banner_screen_init */
#include "rr.h"

int SetDispMask();
int gfx_init();
int obj_draw_setup();
int cd_music_set_fade();
int cd_music_play();
int banner_screen_init();
extern int D_8007C4C8;
extern int D_8012CF60;
extern int D_80173138;
extern short D_80173310;
extern short D_801733B8;
extern short D_801D34F8;
extern int D_801D35D8;
extern char D_801D7770;
extern char D_801D7771;
extern char D_801D7772;
extern char D_801D7773;
extern int D_801D77C8;

void name_entry_init(void) {
    if ((D_8012D088 != 0) || (D_801733B8 != 0) || (D_8007C210 != 4) || (D_8007C4C8 < D_801D77C8)) {
        banner_screen_init();
        return;
    }
    SetDispMask(0);
    gfx_init(0x18, 0x30, 0x88);
    obj_draw_setup(5);
    D_80173310 = 0;
    D_8012CF60 = 0;
    D_801D35D8 = 0x1480;
    D_80173138 = 0;
    D_801D7770 = 0x41;
    D_801D7771 = 0x41;
    D_801D7772 = 0x41;
    D_801D7773 = 0;
    D_801D34F8 = 0xE;
    cd_music_play();
    cd_music_set_fade(0x7F);
}
