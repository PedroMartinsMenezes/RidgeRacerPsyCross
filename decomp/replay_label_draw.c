/* 0x8002B1A0: HUD: the blinking REPLAY label (hud_label at 44,24 every 8 frames) over a tile 88x20 at 24,18, unless D_801734B0 */
#include "rr.h"

void *hud_add_tile();
extern char D_800771B0[];         /* "REPLAY" */
extern u_short D_80173310;
extern int D_801734B0;

void replay_label_draw(void) {
    u_long *ot;

    ot = &DB->ot[0xB6C / 4];
    if (D_801734B0 == 0) {
        if (D_80173310 & 8) {
            hud_label(0x2C, 0x18, D_800771B0, 0x64);
        }
        PRIM_CURSOR = hud_add_tile(ot, PRIM_CURSOR, 0x18, 0x12, 0x58, 0x14, 0, 0, 0);
    }
}
