#include "rr.h"

/* 0x80029120: the gear column (six sprites, the engaged one highlighted)
 * and the gear number. */
void hud_draw_gear(int gear)
{
    SPRT *cur, *sp;
    DR_MODE *p;
    int i, x, u, y;

    i = 0;
    x = 8;
    cur = PRIM_CURSOR;
    u = 0;
    y = 0xB0;
    sp = cur;
    do {
        SetSprt(cur);
        sp->x0 = x;
        sp->y0 = y;
        sp->w = 24;
        sp->h = x;
        sp->u0 = u;
        sp->v0 = i != gear ? 0x28 : 0x20;
        sp->clut = 0x7A02;
        SetShadeTex(cur, 1);
        AddPrim(&DB->ot[0x2DB], sp++);
        cur++;
        u += 24;
        y += 8;
        i++;
    } while (i < 6);
    p = hud_add_digit8(cur, 296, 208, gear + 1, 100);
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 320, 0), &D_80077128);
    AddPrim(&DB->ot[0x2DB], p);
    PRIM_CURSOR = p + 1;
}
