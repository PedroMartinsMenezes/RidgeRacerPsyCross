/* 0x80012550: CD-DA music: cd_music_resume and cd_music_set_fade(0) (full volume, no fade): the race music at the green light, and again after race_leave(0x1D) for the results replay */
#include "rr.h"

int cd_music_set_fade();
int cd_music_resume();

void race_music_start(void) {
    cd_music_resume();
    cd_music_set_fade(0);
}
