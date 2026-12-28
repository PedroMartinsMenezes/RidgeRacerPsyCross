/* 0x8003A5A4: CD-DA music, state 1: CdControlB(CdlStop) once */
/* From rr-decomp src/fn/func_8003A5A4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u8 D_801734A8;       /* stopped (CdlStop sent) */
void CdControlB(u8 com, u8 *param, u8 *result);

void cd_music_stop(void) {
    u8 unused[8];
    if (D_801734A8 == 0) {
        CdControlB(8, 0, 0);            /* CdlStop */
        D_801734A8 = 1;
    }
}
