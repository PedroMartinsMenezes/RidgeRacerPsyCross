/* 0x8003A600: CD-DA music, state 2: CdControlB(CdlPause) once */
/* From rr-decomp src/fn/func_8003A600.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u8 D_801D7E50;       /* paused (CdlPause sent) */
void CdControlB(u8 com, u8 *param, u8 *result);

void cd_music_pause(void) {
    u8 unused[8];
    if (D_801D7E50 == 0) {
        CdControlB(9, 0, 0);            /* CdlPause */
        D_801D7E50 = 1;
    }
}
