/* 0x80031D54: Memory card: draws the load screen's title and its list of saves (two columns of 8, the chosen one highlighted, card_time_draw) */
/* From rr-decomp src/fn/func_80031D54.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 b[0x18]; } Ent;
extern s16 D_8012CFD8, D_80173330; extern Ent D_80173194[]; extern char D_800105FC[], D_80077268[];
void text_draw_font16(s32, s32, char *, s32); void card_time_draw(s32, s32, Ent *, s32);
void card_load_list_draw(void) {
    s32 i, x, y;
    text_draw_font16(0x20, 0x20, D_800105FC, 0x7C);
    text_draw_font16(0x20, 0x40, D_80077268, 0x7A);
    x = 0x10;
    y = 0x20;
    for (i = 0; i < D_8012CFD8; i++) {
        s32 a = i / 8 * 144 + 16; s32 xa = x + a; s32 b = (i & 7) * 16 + 0x30; card_time_draw(xa, y + b, &D_80173194[i], (D_80173330 == i) ? 0x78 : 0xC5);
    }
}
