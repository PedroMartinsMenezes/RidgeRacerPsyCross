/* 0x8003A640: CD-DA music: state 3 (request play), clears the pause flag */
#include "rr.h"

extern char D_800772A0;
extern char D_801D7E50;

void cd_music_play(void) {
    D_801D7E50 = 0;
    D_800772A0 = 3;
}
