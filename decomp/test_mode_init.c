/* 0x8003D518: Screen 0x13 (GO TO TEST MODE cheat): display off, gfx_init, page 0, sound number 1, screen 0x14 */
#include "rr.h"

int SetDispMask();
int gfx_init();
extern int D_8012D070;
extern short D_80173310;
extern int D_80173420;
extern short D_801D34F8;
extern int D_801D7E28;
extern int D_801E9178;

void test_mode_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    D_80173310 = 0;
    D_8012D070 = 0;
    D_801E9178 = 0;
    D_80173420 = 1;
    D_801D7E28 = 0;
    D_801D34F8 = 0x14;
}
