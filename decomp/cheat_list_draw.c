/* 0x80030E10: Menu: with DISPLAY ALL SECRET (bit 31 of D_8012D020) the 32 cheat codes in two columns of 16 (hud_label at x 16 and 160): an enabled code shows its name (D_800746A0), the others their button letters (D_80074720) */
/* From rr-decomp src/fn/func_80030E10.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s32 D_8012D020;              /* enabled cheats, one bit each */
extern GPTR(char) D_800746A0[];     /* the 32 names */
extern GPTR(char) D_80074720[];     /* the 32 codes */
void hud_label(s32 x, s32 y, char *text, s32 colour);

/* DISPLAY ALL SECRET (bit 31): two columns of 16, the name when enabled, else the code */
void cheat_list_draw(void) {
    s32 i, j, bit, x, k;
    GPTR(char) *names;
    GPTR(char) *codes;
    char *s;
    s32 c;
    if (D_8012D020 >= 0) {
        return;
    }
    bit = 1; j = 0; names = D_800746A0; codes = D_80074720; x = 2;
    do {
        i = 0;
        k = j * 16;
        do {
            if (D_8012D020 & bit) c = 100; else c = 100;
            if (D_8012D020 & bit) s = names[k + i]; else s = codes[k + i];
            hud_label(x * 8, (i + 1) * 8, s, c);
            i++;
            bit <<= 1;
        } while (i < 16);
        j++; x += 18;
    } while (j < 2);

}
