/* 0x8003247C: Menu: the memory card save menu's start (screen 0x20 of the table at 0x80070EA4; card_save_menu is screen 0x21): like card_load_menu_init, also D_8012D080 = 0; card_dir_scan, D_80173370 = D_8012CFD8 + 2, then screen 0x21 */
#include "rr.h"

int SetDispMask();
int gfx_init();
int card_dir_scan();
extern int D_8007C240;
extern int D_8007C4D0;
extern short D_8012CFD8;
extern int D_8012D080;
extern short D_80173310;
extern int D_80173370;
extern short D_801D34F8;

void card_save_menu_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    D_80173310 = 0;
    D_8007C4D0 = 0;
    D_8012D080 = 0;
    D_8007C240 = 0;
    card_dir_scan();
    D_801D34F8 = 0x21;
    D_80173370 = D_8012CFD8 + 2;
}
