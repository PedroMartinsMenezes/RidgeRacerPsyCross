/* 0x80025C70: Replay: car_draw(0x801E9250, 1), the first car of the rival table (the one race_record_update records with the player); called only by the two replay screens (replay_demo_update, replay_results_update) */
#include "rr.h"

int car_draw();
extern int D_801E9250;

void replay_rival_draw(void) {
    car_draw(&D_801E9250, 1);
}
