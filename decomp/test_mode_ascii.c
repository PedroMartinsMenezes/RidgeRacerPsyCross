/* 0x8003D704: Test mode page 1: ASCII CHARACTERS CHECK, the font's 64 characters from 0x20 in two brightnesses */
/* From rr-decomp src/fn/func_8003D704.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D35AE;      /* pad: buttons pressed this frame */
extern s32 D_801E9178;      /* the test mode page */
extern char D_80010800[], D_80010814[];
void hud_label(s32 x, s32 y, char *text, s32 colour);

/* test mode page ASCII: the characters 0x20..0x5F in two colours */
void test_mode_ascii(void) {
    char buf[8];
    s32 i, j;
    hud_label(0x20, 0xC8, D_80010800, 0x7F);
    if (D_801D35AE & 0x800) {           /* START: back to the menu */
        D_801E9178 = 0;
    }
    hud_label(0x48, 0x20, D_80010814, 0x64);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            buf[0] = j + 0x20 + i * 16;
            buf[1] = 0;
            hud_label(0x20 + j * 8, (i + 8) * 8, buf, 0x64);
            hud_label(0x20 + j * 8, (i + 13) * 8, buf, 0x7F);
        }
    }
}
