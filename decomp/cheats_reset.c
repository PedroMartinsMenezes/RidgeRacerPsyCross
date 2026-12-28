/* 0x80030DE0: Menu: every cheat off (D_8012D020 = 0), the history index D_8012CFB8 = 0 and cheat_history_clear */
#include "rr.h"

int cheat_history_clear();
extern short D_8012CFB8;
extern int D_8012D020;

void cheats_reset(void) {
    D_8012D020 = 0;
    D_8012CFB8 = 0;
    cheat_history_clear();
}
