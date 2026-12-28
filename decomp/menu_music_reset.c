/* 0x8001CD90: Menu music: no request pending (D_801E90B0 = 0), D_8007C518 = 0 (game_main, race quit, music select) */
#include "rr.h"

extern int D_8007C518;
extern int D_801E90B0;

void menu_music_reset(void) {
    D_8007C518 = 0;
    D_801E90B0 = 0;
}
