/* 0x8001CEC8: Menu music: (arg, passed on) menu_music_tick, and after 7200 frames on a track (D_801E90C8) switches to track 9 (menu_music_demo) */
#include "rr.h"

int menu_music_tick();
int menu_music_demo();
extern int D_801E90B0;
extern int D_801E90C8;

void menu_music_update(int arg0) {
    int temp_v0;

    menu_music_tick(arg0);
    if (D_801E90B0 == -1) {
        temp_v0 = D_801E90C8 + 1;
        D_801E90C8 = temp_v0;
        if (temp_v0 >= 0x1C21) {
            menu_music_demo();
        }
    }
}
