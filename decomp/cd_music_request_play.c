/* 0x8003A65C: CD-DA music, state 3: arms the play (D_80173440 = 1) and goes back to state 0 */
#include "rr.h"

extern char D_800772A0;
extern char D_80173440;

void cd_music_request_play(void) {
    D_80173440 = 1;
    D_800772A0 = 0;
}
