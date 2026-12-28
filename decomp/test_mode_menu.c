/* 0x8003D580: Test mode page 0: the menu (EXIT, ASCII, KEY, BACK UP CARD, CD-DA, SE, BGM, SAVE REPLAY; 0x800753D4), up / down, X opens a page (D_801E9178), EXIT or START back to the title */
/* From rr-decomp src/fn/func_8003D580.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D35AE;              /* pad: buttons pressed this frame */
extern u16 D_80173310;              /* frame counter (blinks the cursor) */
extern s16 D_801D34F8;              /* the game screen */
extern GPTR(char) D_800753D4[];     /* the page names, NULL-terminated */
extern s32 D_8012D070;              /* the cursor */
extern s32 D_801E9178;              /* the page */
extern char D_80077328[], D_800107EC[];
void hud_label(s32 x, s32 y, char *text, s32 colour);

void test_mode_menu(void) {
    GPTR(char) *s;
    s32 n;
    if (D_801D35AE & 0x800) {           /* START: back to the title */
        D_801D34F8 = 2;
    }
    s = D_800753D4;
    for (n = 0; *s; n++) {
        hud_label(0x60, n * 8 + 0x28, *s, 0x64);
        s++;
    }
    hud_label(0x50, (D_8012D070 + 5) * 8, D_80077328, (D_80173310 & 8) ? 0x64 : 0x7F);
    hud_label(0x20, 0xC8, D_800107EC, 0x7F);
    if ((D_801D35AE & 0x1000) && D_8012D070 > 0) {          /* Up */
        D_8012D070--;
    }
    if ((D_801D35AE & 0x4000) && D_8012D070 < n - 1) {      /* Down */
        D_8012D070++;
    }
    if (D_801D35AE & 0x40) {                                /* Cross */
        D_801E9178 = D_8012D070;
        if (!D_8012D070) {
            D_801D34F8 = 2;
        }
    }
}
