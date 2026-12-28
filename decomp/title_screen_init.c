/* 0x8001CF28: Menu: the title screen's start (screen 2 of the table at 0x80070EA4; title_screen_update is screen 3). Every other time (D_801E91A0 odd) records_screen_init instead, so the attract loop alternates title and records; else display off, gfx_init(24, 48, 136), tex_bank_set(-1), counters cleared, the backdrop's start (backdrop_init), menu music 8, then screen 3 */
#include "rr.h"

int SetDispMask();
int gfx_init();
int menu_music_request();
int backdrop_init();
int tex_bank_set();
int records_screen_init();
extern int D_8012CD30;
extern short D_8012CDB8;
extern int D_8012D010;
extern short D_80173310;
extern short D_801D34F8;
extern u_short D_801E91A0;

void title_screen_init(void) {
    u_short temp_v0;

    temp_v0 = D_801E91A0;
    D_801E91A0 = temp_v0 + 1;
    if (temp_v0 & 1) {
        records_screen_init();
        return;
    }
    SetDispMask(0);
    D_8012CDB8 = 0x80;
    gfx_init(0x18, 0x30, 0x88);
    tex_bank_set(-1);
    D_80173310 = 0;
    D_8012D010 = 0;
    backdrop_init();
    menu_music_request(8);
    D_8012CD30 = 0;
    D_801D34F8 = 3;
}
