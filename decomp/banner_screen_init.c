/* 0x8003B4C4: Screen 0xF: display off, gfx_init, screen 0x10 (banner_screen_update), D_8012CD30 = 100; also name_entry_init's way out when no record was made */
#include "rr.h"

int SetDispMask();
int gfx_init();
extern int D_8012CD30;
extern short D_80173310;
extern short D_801D34F8;
extern short D_801E91A0;

void banner_screen_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    D_80173310 = 0;
    D_801D34F8 = 0x10;
    D_801E91A0 = 0;
    D_8012CD30 = 0x64;
}
