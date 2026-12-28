/* 0x80031EC4: Memory card: draws the save screen's title, its prompt and its list of saves */
/* From rr-decomp src/fn/func_80031EC4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[0x18]; } SaveEntry;
extern s16       D_8012CFD8;    /* number of saves on the card */
extern s16       D_80173330;    /* the selected one */
extern SaveEntry D_80173194[];
extern char D_80010610[], D_80077268[], D_80010624[];
void text_draw_font16(s32 x, s32 y, char *text, s32 colour);
void card_time_draw(s32 x, s32 y, SaveEntry *e, s32 colour);

void card_save_list_draw(void) {
    u8 unused[0x28];
    s32 i, x, y;
    text_draw_font16(0x20, 0x20, D_80010610, 0x79);
    text_draw_font16(0x20, 0x40, D_80077268, 0x7A);
    text_draw_font16(0x20, 0x50, D_80010624, 0x7B);
    x = 0x10;
    y = 0x20;
    for (i = 0; i < D_8012CFD8; i++) {
        s32 col = i / 8 * 144 + 16;         /* two columns of 8 */
        s32 xa = x + col;
        s32 row = (i & 7) * 16 + 0x40;
        card_time_draw(xa, y + row, &D_80173194[i], (D_80173330 == i) ? 0x78 : 0xC5);
    }
}
