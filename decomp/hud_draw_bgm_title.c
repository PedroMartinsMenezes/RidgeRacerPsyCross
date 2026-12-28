#include "rr.h"

extern char  D_80077154[];               /* "%d %s" (?) */
extern char *D_8007307C[];               /* track names */

/* 0x8001D5D4: the music caption, scrolling in as t grows. */
void hud_draw_bgm_title(int x, int y, int track, int t)
{
    char  line[32];
    u_long *ot;
    int   start, i;
    char  c;

    start = 20 - t / 10;
    ot = &DB->ot[0x2DB];
    if (start < 0) start = 0;
    c = ' ';
    for (i = 31; i >= 0; i--)
        line[i] = c;
    sprintf(line + start, D_80077154, track, D_8007307C[track]);
    line[20] = 0;
    PRIM_CURSOR = text_draw_big(ot, PRIM_CURSOR, x, y, line);
}
