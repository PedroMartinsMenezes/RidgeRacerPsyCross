/* 0x80031378: Memory card: 1 when a file name starts with the game's save prefix (0x80077248) followed by digits */
/* From rr-decomp src/fn/func_80031378.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern char *D_80077248;   /* "BISLPS-00001" */

/* is it a Ridge Racer save? product code (12 chars) + 8 digits */
s32 card_name_is_save(char *name) {
    s32 i;
    for (i = 0; i < 12; i++) if (D_80077248[i] != name[i]) return 0;
    for (i = 0; i < 8; i++) if ((u32)(name[i + 12] - '0') >= 10) return 0;
    V0_RETURN(GUEST(name + i));     /* $v0: name + 8, the loop's last address (non-zero: yes) */
}
