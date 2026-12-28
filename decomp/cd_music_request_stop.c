/* 0x8003A588: CD-DA music: asks for the music to stop: state D_800772A0 = 1, so cd_music_update runs cd_music_stop, which sends CdControlB(CdlStop) once (D_801734A8 cleared here, set there); race_leave */
#include "rr.h"

extern char D_800772A0;
extern char D_801734A8;

void cd_music_request_stop(void) {
    D_801734A8 = 0;
    D_800772A0 = 1;
}
