/* 0x8002ACD4: Replay: the demo replay kept in the EXE (0x8005F560: course flags, length, then the frames) becomes the recorded replay: course_layout_setup, D_8007C4F8 = the frames, D_801D77C0 = 1 (a replay exists), length D_801D77F0 (from game_init) */
/* From rr-decomp src/fn/func_8002ACD4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u8 D_8005F560[]; extern u8 D_8005F562, D_8005F563;
extern u8 *D_8007C4F8; extern s16 D_801D77C0; extern s32 D_801D7E88, D_801D77F8, D_801734B0, D_80173478, D_801D77F0;
void course_layout_setup(s32, s32);
void replay_load_builtin(void) {
    course_layout_setup(D_8005F560[0] == 0, 0);
    D_8007C4F8 = D_8005F560 + 4;
    D_801D77C0 = 1;
    D_801D7E88 = 0;
    D_801D77F8 = 2;
    D_801734B0 = 1;
    D_80173478 = 2;
    D_801D77F0 = (D_8005F563 << 8) + D_8005F562;
}
