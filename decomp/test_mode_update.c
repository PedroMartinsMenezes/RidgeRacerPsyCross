/* 0x8003DF58: Screen 0x14: TEST MODE title and the page handler from the table 0x80075420 by D_801E9178 */
/* From rr-decomp src/fn/func_8003DF58.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef void (*TestPageFn)(void);
extern u16 D_80173310;               /* frames since the screen opened */
extern s32 D_801E9178;               /* the page */
extern GFN(TestPageFn) D_80075420[]; /* one handler per page */
extern char D_80010994[];            /* the title */
void SetDispMask(s32 mask);
void hud_label(s32 x, s32 y, char *text, s32 colour);

void test_mode_update(void) {
    if (D_80173310++ == 2) {
        SetDispMask(1);
    }
    hud_label(0x78, 0x18, D_80010994, 0x7F);
    GCALL(D_80075420[D_801E9178])();
}
