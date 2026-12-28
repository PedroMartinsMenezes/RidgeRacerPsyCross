/* 0x80031B24: Memory card: the time in milliseconds written in a save's file name (6 digits) */
/* From rr-decomp src/fn/func_80031B24.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
s32 card_name_time(u8 *s) {
    s32 r;
    r = (s[12] - '0') * 60000;
    r += (s[13] - '0') * 10000;
    r += (s[14] - '0') * 1000;
    r += (s[15] - '0') * 100;
    r += (s[16] - '0') * 10;
    r += s[17] - '0';
    return r;
}
