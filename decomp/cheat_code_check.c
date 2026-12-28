/* 0x80030F30: Menu: the title screen's cheat codes: each new button (D_801D35AE) goes into an 8-entry history (D_801D77E0 ring, index D_8012CFB8); on a direction, Triangle or Square (0xF090) the last 8 buttons are compared with the 32 codes (cheat_code_button per letter); a match clears the history (cheat_history_reset) and returns the code number, else -1. cheat codes: 32 entries, names at D_800746A0 (bit n of D_8012D020): 0 GO TO TEST MODE, 1 MOVE FLAG, 2 SEMI-TRANS FLAG, 3 SELECT ALL CARS, 4 GO TO FIRST ENDING, 5 13TH CAR, 6 ALL VIEW-TRANS, 7 GALS, 8 GO TO FINEL ENDING, 9 ALL CLEAR!!, 10 DEEP DPQ, 16 CONTROLLER TEST, 31 DISPLAY ALL SECRET (11..15, 17..30 unnamed); sequences of 8 at D_80074720 in the letters A Up, B Down, C Left, D Right, E Triangle, G Square (e.g. 'CCCCCCCC' = 8 x Left) */
/* From rr-decomp src/fn/func_80030F30.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u8 *D_80074720[32];   /* the 32 secret codes, 8 letters each (A=up B=down C=left D=right E=triangle G=square) */
extern u16 D_8012CFB8;       /* position in the input ring */
extern u16 D_801D35AE;       /* pad: buttons pressed this frame */
extern u16 D_801D77E0[8];    /* last 8 presses */
void cheat_list_draw(void);
void cheat_history_reset(s32 code);
s32 cheat_code_button(s32 letter);  /* letter -> button mask */

/* main menu secret code detector: returns the code index, or -1 */
s32 cheat_code_check(void) {
    u16 pressed = D_801D35AE;
    s32 i, j;

    cheat_list_draw();
    if (pressed != 0) {
        D_801D77E0[D_8012CFB8 & 7] = pressed;
        if (pressed & 0xF090) {
            D_8012CFB8++;
            for (i = 0; i < 32; i++) {
                for (j = 0; j < 8; j++) {
                    if (D_801D77E0[(D_8012CFB8 + j) & 7] != cheat_code_button(D_80074720[i][j])) break;
                }
                if (j == 8) {
                    cheat_history_reset(i);
                    return i;
                }
            }
        }
    }
    return -1;
}
