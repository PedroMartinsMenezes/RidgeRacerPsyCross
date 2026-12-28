#include "rr.h"

/* 0x80028C1C: links six prebuilt HUD primitives into the HUD's OT entry. */
void hud_add_static_prims(void)
{
    u_long *ot = &DB->ot[0x2DA];

    AddPrim(ot, &DB->hud_sprt[0]);
    AddPrim(ot, &DB->hud_sprt[1]);
    AddPrim(ot, &DB->hud_sprt[2]);
    AddPrim(ot, &DB->hud_sprt[3]);
    AddPrim(ot, &DB->hud_sprt[4]);
    AddPrim(ot, &DB->hud_mode);
}
