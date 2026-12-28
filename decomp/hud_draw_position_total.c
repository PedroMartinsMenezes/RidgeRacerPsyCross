#include "rr.h"

extern short D_801D7E58;                 /* number of cars (?) */

/* 0x8002AB88: the "/12" of "POSITION nn/12" (the number of cars). */
void hud_draw_position_total(void)
{
    int n = D_801D7E58;
    int tens = n / 10 * 16;
    int units = n % 10 * 16;
    u_long *ot = &DB->ot[0x2DA];
    DR_MODE *p = PRIM_CURSOR;

    p = hud_add_sprite(ot, p, 208, 24, 16, 16, tens, 0xB0, 0x80);
    p = hud_add_sprite(ot, p, 224, 24, 16, 16, units, 0xB0, 0x80);
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 320, 0), &D_80077128);
    AddPrim(ot, p);
    PRIM_CURSOR = p + 1;
}
