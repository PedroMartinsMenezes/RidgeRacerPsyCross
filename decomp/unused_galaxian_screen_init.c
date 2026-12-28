/* 0x8002E3AC: Screen 0xA (unreachable: nothing sets screen 0xA; the boot Galaxian is loading_start -> galaxian_init): display off, gfx_init, galaxian_init, screen 0xB */
#include "rr.h"

int SetDispMask();
int gfx_init();
int galaxian_init();
extern short D_80173310;
extern short D_801D34F8;

void unused_galaxian_screen_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    galaxian_init();
    D_80173310 = 0;
    D_801D34F8 = 0xB;
}
