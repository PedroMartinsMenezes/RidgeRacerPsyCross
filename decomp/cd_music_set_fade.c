/* 0x8003A1AC: CD-DA music: the volume fade step D_8007729E applied by cd_music_play_tick (-2 at the finish) */
#include "rr.h"

extern short D_8007729E;

void cd_music_set_fade(short arg0) {
    D_8007729E = arg0;
}
