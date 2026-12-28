/* 0x8003EC5C: Menu: the records menu's start (screen 0x17 of the table at 0x80070EA4): display off, gfx_init(0, 0, 0), frame counter D_80173310 = 0, then screen 0x18 = records_menu */
#include "rr.h"

int SetDispMask();
int gfx_init();
extern short D_80173310;
extern short D_801D34F8;

void records_menu_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    D_80173310 = 0;
    D_801D34F8 = 0x18;
}
