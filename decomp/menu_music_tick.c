/* 0x8001CE0C: Menu music: counts down the pending request (D_801E90B0) and plays it, or starts play (fade 0x7F) */
#include "rr.h"

int menu_music_request();
int cd_music_set_fade();
int cd_music_play();
extern int D_8007C518;
extern int D_801E90B0;
extern int D_801E90C8;

void menu_music_tick(int arg0) {
    int temp_v0;
    int temp_v1;
    int var_a0;

    var_a0 = arg0;
    temp_v1 = var_a0;
    if (D_801E90B0 > 0) {
        temp_v0 = D_801E90B0 - 1;
        D_801E90B0 = temp_v0;
        if (temp_v0 == 0) {
            var_a0 = D_8007C518;
            if (var_a0 > 0) {
                menu_music_request(var_a0);
                return;
            }
            goto block_5;
        }
    } else if (D_801E90B0 == 0) {
block_5:
        if (temp_v1 != 0) {
            cd_music_play(var_a0);
            cd_music_set_fade(0x7F);
            D_801E90C8 = 0;
            D_801E90B0 = -1;
        }
    }
}
