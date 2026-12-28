/* 0x8001D538: Menu: (x, y, track) the track's name in big letters (text_draw_big) from sprintf with the format D_80077154 '%d %s' and the name table D_8007307C (1 RIDGE RACER, 2 RARE HERO, 3 FEELING OVER, 4 ROTTERDAM NATION, 5 SPEEDSTER, 6 RHYTHM SHIFT; 0 / 7 RANDOM PLAY); music_select_draw shows it at (128, 204) */
/* From rr-decomp src/fn/func_8001D538.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern char *D_8007307C[];  /* the BGM titles */
extern char  D_80077154[];  /* the format */
extern u8   *D_8012CF68;    /* the frame buffer block (ordering table first) */
s32 sprintf(char *buf, const char *fmt, ...);
u32 text_draw_big(u32 *ot, u32 p, s32 x, s32 y, char *text);

#define SCRATCH_CURSOR  (*GADDR(u32 *, 0x1F800000))   /* next free primitive */

void music_title_draw(s32 x, s32 y, s32 n) {
    char buf[256];
    u32 p = SCRATCH_CURSOR;
    u32 *ot = (u32 *)(D_8012CF68 + 0xB6C);
    sprintf(buf, D_80077154, n, D_8007307C[n]);
    SCRATCH_CURSOR = text_draw_big(ot, p, x, y, buf);
}
