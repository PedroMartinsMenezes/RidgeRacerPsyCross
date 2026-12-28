/* 0x8001CDA8: Menu music: asks menu_music_tick to start the menu music in 120 frames (D_801E90B0 = 0x78) */
#include "rr.h"

extern int D_801E90B0;

void menu_music_delay_start(void) {
    D_801E90B0 = 0x78;
}
