/* 0x80030EF4: Menu: cheat_history_clear (a matched code starts the history over) */
#include "rr.h"

int cheat_history_clear();

void cheat_history_reset(void) {
    cheat_history_clear();
}
