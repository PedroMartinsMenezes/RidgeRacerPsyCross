/* 0x80031E48: Memory card: the blinking cursor beside the chosen save (two columns of 8) */
/* From rr-decomp src/fn/func_80031E48.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_8007C4D0; extern u16 D_80173310; extern char D_80077270[];
void text_draw_font16(s32, s32, char *, s32);
void card_cursor_draw(s32 a) {
    s32 n = D_8007C4D0;
    s32 k, c;
    if (a + 8 < n) {
        k = 1;
        n -= 8;
    } else {
        k = 0;
    }
    text_draw_font16(k * 144 + 16, n * 16 + 0x40, D_80077270, (D_80173310 & 8) ? 0x79 : 0x7A);
}
