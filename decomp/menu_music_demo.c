/* 0x8001CEA0: Menu music: requests track 9 and restarts the idle count */
#include "rr.h"

int menu_music_request();
extern int D_801E90C8;

void menu_music_demo(void) {
    menu_music_request(9);
    D_801E90C8 = 0;
}
