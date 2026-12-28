/* 0x8003EAAC: Menu: the records screen's start (screen 0x1B; the screen table at 0x80070EA4, one word per screen: this one at 0x80070F10, records_screen_update the next): display off, D_8012CDB8 = 0x80, gfx_init(8, 32, 64) (dark blue background), tex_bank_set(-1) (texture bank mode 2), frame counter 0, backdrop_init (the backdrop's start), then screen 0x1C = records_screen_update */
#include "rr.h"

int SetDispMask();
int gfx_init();
int backdrop_init();
int tex_bank_set();
extern short D_8012CDB8;
extern short D_80173310;
extern short D_801D34F8;

void records_screen_init(void) {
    SetDispMask(0);
    D_8012CDB8 = 0x80;
    gfx_init(8, 0x20, 0x40);
    tex_bank_set(-1);
    D_80173310 = 0;
    backdrop_init();
    D_801D34F8 = 0x1C;
}
