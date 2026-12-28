/* 0x8003DE90: Test mode page 7: SAVE REPLAY DATA: replay_save_pc once, SAVE OK! / SAVE ERROR! */
/* From rr-decomp src/fn/func_8003DE90.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
void hud_label(s32 x, s32 y, char *s, s32 c);
s32 replay_save_pc(void);
extern char D_80010800[], D_80010968[], D_8001097C[], D_80010988[];
extern s32 D_800775D4, D_801D7E28, D_801E9178;
extern u16 D_801D35AE;
void test_mode_save_replay(void) {
    if (D_801D7E28 == 0) {
        D_800775D4 = replay_save_pc();
        D_801D7E28 = 1;
    }
    hud_label(0x20, 0xC8, D_80010800, 0x7F);
    if (D_801D35AE & 0x800) {
        D_801E9178 = 0;
        D_801D7E28 = 0;
    }
    hud_label(0x58, 0x20, D_80010968, 0x64);
    hud_label(0x60, 0x30, D_800775D4 ? D_8001097C : D_80010988, D_800775D4 ? 0x64 : 0x7F);
}
