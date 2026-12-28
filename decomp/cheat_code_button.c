/* 0x80030F14: Menu: (letter) the pad mask of a cheat code letter, D_8007469C[letter]: A 0x1000 Up, B 0x4000 Down, C 0x8000 Left, D 0x2000 Right, E 0x10 Triangle, F 0x40 Cross, G 0x80 Square */
/* From rr-decomp src/fn/func_80030F14.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s32 D_8007469C[];    /* pad mask per letter A..G */

s32 cheat_code_button(s32 letter) {
    return D_8007469C[letter];
}
