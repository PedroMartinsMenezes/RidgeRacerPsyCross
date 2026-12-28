/* 0x8003D7EC: Test mode page 2: KEY TEST: the 16 button bits and the analog bytes of the pad */
/* From rr-decomp src/fn/func_8003D7EC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D35AE;      /* pad: pressed this frame */
extern u16 D_801D35AA;      /* pad: held */
extern s16 D_801D35BC, D_801D35B2, D_801D35B4, D_801D35B6;
extern s32 D_801E9178;      /* the test mode page */
extern u8  D_80173170[];    /* the pad's receive buffer */
extern char D_80010800[], D_8001082C[], D_80010838[], D_80010854[], D_8007732C[], D_80077330[];
extern char D_80010860[], D_8001087C[], D_80010898[], D_800108B4[];
void hud_label(s32 x, s32 y, char *text, s32 colour);
s32 sprintf(char *buf, const char *fmt, ...);

/* test mode page KEY: the 16 buttons and the 4 analog bytes */
void test_mode_key(void) {
    char buf[256];
    u8 *pad;
    s32 i, bit, x;
    hud_label(0x20, 0xC8, D_80010800, 0x7F);
    pad = D_80173170;
    if (D_801D35AE & 0x800) {
        D_801E9178 = 0;
    }
    hud_label(0x78, 0x20, D_8001082C, 0x64);
    hud_label(0x20, 0x48, D_80010838, 0x64);
    hud_label(0x20, 0x50, D_80010854, 0x64);
    for (i = 0, bit = 0x8000, x = 0x78; i < 16; x += 8, i++, bit >>= 1) {
        hud_label(x, 0x50, (D_801D35AA & bit) ? D_8007732C : D_80077330, 0x64);
    }
    sprintf(buf, D_80010860, pad[4], D_801D35BC);
    hud_label(0x20, 0x70, buf, 0x64);
    sprintf(buf, D_8001087C, pad[5], D_801D35B2);
    hud_label(0x20, 0x78, buf, 0x64);
    sprintf(buf, D_80010898, pad[6], D_801D35B4);
    hud_label(0x20, 0x80, buf, 0x64);
    sprintf(buf, D_800108B4, pad[7], D_801D35B6);
    hud_label(0x20, 0x88, buf, 0x64);
}
