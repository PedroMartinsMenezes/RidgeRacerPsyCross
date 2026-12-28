/* 0x80031044: Menu: when the title screen is left with a button: GO TO TEST MODE (bit 0) with Up held, or GO TO FINEL ENDING (bit 8) with Down held, screen 0x13; ALL CLEAR!! (bit 9) with Left held, screen 8 */
/* From rr-decomp src/fn/func_80031044.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u32 D_8012D020;   /* debug / secret option flags ("ADJUST MODE") */
extern u16 D_801D35AA;   /* pad: buttons held */
extern s16 D_801D34F8;   /* game state */
/* title screen, after Start: secret option + direction held */
void cheat_title_shortcuts(void) {
    u16 held = D_801D35AA;
    if ((D_8012D020 & 1) && (held & 0x1000)) D_801D34F8 = 0x13;     /* TEST MODE + up */
    if ((D_8012D020 & 0x100) && (held & 0x4000)) D_801D34F8 = 0x13; /* GO TO FINAL ENDING + down (unfinished) */
    if ((D_8012D020 & 0x200) && (held & 0x8000)) D_801D34F8 = 8;    /* ALL CLEAR + left (unfinished) */
}
