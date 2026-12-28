/* 0x8003A5E4: CD-DA: state 2 (cd_music_pause), D_801D7E50 = 0 (game_race_loop when the race pause opens) */
#include "rr.h"

extern char D_800772A0;
extern char D_801D7E50;

void cd_music_request_pause(void) {
    D_801D7E50 = 0;
    D_800772A0 = 2;
}
