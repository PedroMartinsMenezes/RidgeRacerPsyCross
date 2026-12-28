/* 0x80032DF8: Boot: disc_load_game_files (from game_main) */
#include "rr.h"

int disc_load_game_files();

int game_load_data(void) {
    disc_load_game_files();
    return 0;
}
