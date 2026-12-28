#include "rr.h"

typedef struct {
    char  pad0[0x76];
    short cur_lap;                       /* +0x76 */
    char  pad1[0x7C - 0x78];
    short laps_done;                     /* +0x7C */
    char  pad2[0x98 - 0x7E];
    int   lap_time[8];                   /* +0x98 */
} LapInfo;

typedef struct {
    char    pad0[0x58];
    LapInfo lap;                         /* +0x58 */
} Car;

extern char D_8001028C[];                /* "LAP TIME" (?) */
extern int  D_801D35A0;                  /* laps in the race (?) */

/* 0x800203F0: the "LAP TIME" caption and one time per lap done. */
void hud_draw_lap_times(Car *car)
{
    LapInfo *lap;
    int i;

    hud_label(248, 24, D_8001028C, 0x7F);
    lap = &car->lap;
    for (i = 0; i < lap->laps_done && i < D_801D35A0; i++)
        hud_time(248, 32 + i * 8, lap->lap_time[i],
                      lap->cur_lap == i ? 0x7F : 0x64, 1000);
}
