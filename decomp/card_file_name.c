/* 0x800313E4: Memory card: the save's file name from the format at 0x80077248: the best time (0x8007C48C as m s ms) and how many courses are cleared (bits of D_80173328) */
/* From rr-decomp src/fn/func_800313E4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern char D_800105BC[];     /* memory card file name format ("bu00:%s..." + record time) */
extern char *D_80077248;      /* product code "BISLPS-00001" */
extern u32 D_80173328;        /* progress bits, counted into the file name */
extern s32 D_8007C48C;        /* best time (ms) */
s32 sprintf(char *, const char *, ...);

/* builds the save file path: the file name shows the best time and progress in the BIOS memory card screen */
void card_file_name(char *path) {
    s32 n, b, t;
    for (n = 0, b = 1; n < 32; n++, b <<= 1) { if (!(b & D_80173328)) break; }
    t = D_8007C48C / 1000;
    sprintf(path, D_800105BC, D_80077248, t / 60, t % 60, D_8007C48C % 1000, n);
}
