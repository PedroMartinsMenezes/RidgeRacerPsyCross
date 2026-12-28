#include "rr.h"

extern short D_8007407C[4][2];           /* needle corners (?) */

/* 0x80028F64: the tachometer needle, a quad turned with the RPM. */
void hud_draw_tacho(int rpm)
{
    int angle = rpm * 10 / 36 + 0x8F0;
    int s = rsin(angle);
    int c = rcos(angle);
    int cx = 272, cy = 192;
    POLY_F4 *p = PRIM_CURSOR;
    short *xy, *v;
    int i;

    SetPolyF4(p);
    SetShadeTex(p, 1);
    xy = &p->x0;
    for (i = 0; i < 4; i++) {
        *xy++ = cx + (c * D_8007407C[i][0] - s * D_8007407C[i][1]) / 4096 / 2;
        *xy++ = cy + (s * D_8007407C[i][0] + c * D_8007407C[i][1]) / 4096 / 2;
    }
    p->r0 = 0xFF;
    p->g0 = 0xFF;
    p->b0 = 0x80;
    AddPrim(&DB->ot[0x2DB], p++);
    PRIM_CURSOR = p;
}
