/* 0x80014A74: Race: (t) the start countdown sounds: sfx 0x0B, 0x0C, 0x0D, 0x0E at frames 120, 150, 180, 210 of the start (called @800150CC with the same counter hud_draw_start_signal draws from) */
#include "rr.h"

int sfx_start();

void race_countdown_sfx(int arg0) {
    if (arg0 == 0x78) {
        sfx_start(0xB);
    }
    if (arg0 == 0x96) {
        sfx_start(0xC);
    }
    if (arg0 == 0xB4) {
        sfx_start(0xD);
    }
    if (arg0 == 0xD2) {
        sfx_start(0xE);
    }
}
