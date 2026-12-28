/* 0x8001B284: Car: (car) the launch at the green light (game_race_loop, frame 211 of the start): from the engine speed against 7500 rpm (the smoothed RPM D_801D7800) the start wheelspin D_8012CFF0 = 1000 + the shortfall, or 1000 + 6 x the excess when over-revving, which also halves +0xB0; car_handle_spin wears it down */
#include "rr.h"

extern int D_8012CFF0;
extern int D_801D7800;

void car_start_launch(int *car) {
    int diff;
    int spin;

    diff = D_801D7800 - 7500;
    if (diff < 0) {
        spin = -diff;
    } else {
        spin = diff * 6;
        car[0xB0 / 4] = car[0xB0 / 4] / 2;
    }
    D_8012CFF0 = spin + 1000;
}
