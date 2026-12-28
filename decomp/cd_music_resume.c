/* 0x8003A1BC: CD-DA music: state D_800772A0 = 0 with the play armed (D_80173440 = 1), so cd_music_play_tick sends the play (the same as cd_music_request_play); race_music_start */
#include "rr.h"

extern char D_800772A0;
extern char D_80173440;

void cd_music_resume(void) {
    D_800772A0 = 0;
    D_80173440 = 1;
}
