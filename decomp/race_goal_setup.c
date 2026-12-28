/* 0x8002B66C: Race: at the goal (game_race_loop before the replay results, screen 0x1D): course_env_setup, timers cleared, D_80173468 = D_8012CF50; with D_8012CF50 the replay length D_801D77F0 is capped at 0x50A (the old one kept in D_801E9218) */
#include "rr.h"

int course_env_setup();
extern int D_8012CF50;
extern short D_80173150;
extern short D_80173164;
extern short D_80173310;
extern int D_80173468;
extern int D_801D77F0;
extern short D_801E91A0;
extern int D_801E9218;

void race_goal_setup(void) {
    D_80173164 = 0;
    D_80173150 = 0;
    course_env_setup(D_8007C210 - 1);
    D_80173310 = 0;
    D_801E91A0 = 0;
    D_80173468 = D_8012CF50;
    if ((D_8012CF50 != 0) && (D_801D77F0 >= 0x50B)) {
        D_801E9218 = D_801D77F0;
        D_801D77F0 = 0x50A;
    }
}
