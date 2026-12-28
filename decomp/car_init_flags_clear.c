/* 0x80032E18: Car (guessed): clears D_8012D900 and D_801D7E78 (player_car_init) */
#include "rr.h"

extern int D_8012D900;
extern int D_801D7E78;

void car_init_flags_clear(void) {
    D_8012D900 = 0;
    D_801D7E78 = 0;
}
