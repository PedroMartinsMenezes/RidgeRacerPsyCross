#include "rr.h"

/* 0x8001FE6C: the digital speedometer, three digits. */
void hud_draw_speed(int speed)
{
    int hundreds = speed / 100;
    int tens = speed / 10 % 10;
    int units = speed % 10;
    DR_MODE *p = PRIM_CURSOR;

    p = hud_add_digit8(p, 264, 216, hundreds, 100);
    p = hud_add_digit8(p, 272, 216, tens, 100);
    p = hud_add_digit8(p, 280, 216, units, 100);
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 320, 0), &D_80077128);
    AddPrim(&DB->ot[0x2DB], p);
    PRIM_CURSOR = p + 1;
}
