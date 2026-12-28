/* 0x80021BE0: Rivals: the player's distance to the lap line (0x2800 / course split) into D_80173348 */
/* From rr-decomp src/fn/func_80021BE0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s16 D_8007C210, D_801D77B8, D_8007C32C, D_8007C32E; extern s32 D_8007C260, D_80173348;
void player_progress_update(void) {
    s32 len, d, s;
    len = 0x17000; if (D_8007C210 < 3) len = 0x10000;
    if (D_801D77B8 == 0) {
        s = 0x2800;
        if (D_8007C260 >= s) d = len + s - D_8007C260;
        else d = s - D_8007C260;
        D_80173348 = d + (len * D_8007C32C - D_8007C32E);
    } else if (D_801D77B8 == 1) {
        s = 0xB900; if (D_8007C210 >= 3) s = 0x12900;
        if (D_8007C260 >= s) d = D_8007C260 - s;
        else d = len - s + D_8007C260;
        D_80173348 = d + (len * D_8007C32C - D_8007C32E);
    }
}
