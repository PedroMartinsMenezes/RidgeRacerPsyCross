#include "rr.h"

/* 0x80029A64: the course map at the top left (flipped on the mirrored course). */
void hud_draw_course_map(void)
{
    u_long *ot = &DB->ot[0x2DA];
    int tpage = GetTPage(0, 0, 320, 0);
    DR_MODE *p;

    if (D_8012D088) {
        PRIM_CURSOR = hud_add_sprite_flip(ot, PRIM_CURSOR, 8, 8, 72, 48, 0, 0x68,
                                    D_8007C210 < 3 ? 0x80 : 0x81, tpage);
        return;
    }
    p = hud_add_sprite(ot, PRIM_CURSOR, 8, 8, 72, 48, 0, 0x68, D_8007C210 < 3 ? 0x80 : 0x81);
    SetDrawMode(p, 0, 1, tpage, &D_80077128);
    AddPrim(ot, p++);
    PRIM_CURSOR = p;
}
