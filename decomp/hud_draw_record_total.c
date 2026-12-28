#include "rr.h"

extern char  D_80077188[];               /* "RECORD" (?) */
extern char  D_80077190[];               /* "TOTAL" (?)  */
extern short D_801733B8;                 /* mode (?)     */
extern int   D_801D7628[][2][4];         /* record times [variant][mode][laps - 1] (?) */
extern int   D_8012CD38[][2][4];         /* total times (?) */

/* 0x800201B0: the "RECORD" and "TOTAL" captions and their times. */
void hud_draw_record_total(void)
{
    hud_label(16, 64, D_80077188, 0x7F);
    hud_time(8, 72, D_801D7628[D_8012D088][D_801733B8][D_8007C210 - 1], 100, 1000);
    hud_label(16, 88, D_80077190, 0x7F);
    hud_time(8, 96, D_8012CD38[D_8012D088][D_801733B8][D_8007C210 - 1], 100, 1000);
}
