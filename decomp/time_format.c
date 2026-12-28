/* 0x8003E55C: Text: milliseconds as minutes, seconds and thousandths (sprintf into 0x80010A08) */
/* From rr-decomp src/fn/func_8003E55C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern char D_80010A08[];   /* "%d'%02d\"%03d" */
s32 sprintf(char *, const char *, ...);
char *time_format(char *buf, s32 ms) {
    s32 s = ms / 1000;
    sprintf(buf, D_80010A08, s / 60, s % 60, ms % 1000);
    return buf;
}
