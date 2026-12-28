/* 0x800320E0: Menu: the memory card load menu's start (screen 0x1E of the table at 0x80070EA4; card_load_menu is screen 0x1F): display off, gfx_init(0, 0, 0), frame counter and menu state (D_8007C4D0, D_8007C240) cleared, card_dir_scan (the card's directory), D_80173370 = D_8012CFD8 + 1, then screen 0x1F */
#include "rr.h"

int SetDispMask();
int gfx_init();
int card_dir_scan();
extern int D_8007C240;
extern int D_8007C4D0;
extern short D_8012CFD8;
extern short D_80173310;
extern int D_80173370;
extern short D_801D34F8;

void card_load_menu_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    D_80173310 = 0;
    D_8007C4D0 = 0;
    D_8007C240 = 0;
    card_dir_scan();
    D_801D34F8 = 0x1F;
    D_80173370 = D_8012CFD8 + 1;
}
