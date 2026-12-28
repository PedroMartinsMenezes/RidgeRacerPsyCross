/* 0x8003DC8C: Test mode page 5: SOUND EFFECTS TEST: left / right pick 1..57 (D_80173420), X plays it, triangle sfx_keyoff_all */
/* From rr-decomp src/fn/func_8003DC8C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D35A8[];    /* pad: [3] pressed this frame */
extern s32 D_80173420;      /* the sound effect */
extern s16 D_800775CC;      /* its voice */
extern s32 D_801E9178;      /* the test mode page */
extern char D_80010800[], D_80010954[], D_80077344[];
s32  sfx_start(s32 n);
void sfx_keyoff_all(s32 n);
void hud_label(s32 x, s32 y, char *text, s32 colour);

/* test mode page SE: Left / Right pick a sound effect, Cross plays it, Square stops all */
void test_mode_se(void)
{
    u8 unused[0x78];
    char buf[4];
    s32 n;
    if ((D_801D35A8[3] & 0x8000) && D_80173420 > 1) {
        D_80173420--;
    }
    if ((D_801D35A8[3] & 0x2000) && D_80173420 < 57) {
        D_80173420++;
    }
    if (D_801D35A8[3] & 0x40) {
        D_800775CC = sfx_start(D_80173420);
    }
    if (D_801D35A8[3] & 0x80) {
        sfx_keyoff_all(0x20);
    }
    hud_label(0x20, 0xC8, D_80010800, 0x7F);
    if (D_801D35A8[3] & 0x800) {
        D_801E9178 = 0;
    }
    hud_label(0x58, 0x20, D_80010954, 100);
    n = D_80173420;
    buf[3] = 0;
    buf[0] = n / 100 + '0';
    buf[2] = n % 10 + '0';
    buf[1] = n / 10 % 10 + '0';
    hud_label(0x60, 0x30, D_80077344, 100);
    hud_label(0x80, 0x30, buf, 100);
}
