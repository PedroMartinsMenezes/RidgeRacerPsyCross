/* 0x80030DBC: Menu: clears the 8 buttons of the cheat code history (D_801D77E0..0x801D77EE) */
/* From rr-decomp src/fn/func_80030DBC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s16 D_801D77E0[8];   /* the last 8 buttons pressed (title screen codes) */

void cheat_history_clear(void) {
    s16 *p;
    s32 i;

    i = 7;
    p = &D_801D77E0[7];
    do {
        *p = 0;
        i -= 1;
        p--;
    } while (i >= 0);
}
