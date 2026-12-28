/* 0x8003B51C: Screen (guessed: a screen that only shows a banner, reached through the screen table): display on at frame 2, after 212 frames (about 7 s) screen 0x1B; banner_draw(frame) each frame */
#include "rr.h"

int SetDispMask();
int banner_draw();
extern u_short D_80173310;
extern short D_801D34F8;
extern u_short D_801D77D0;

void banner_screen_update(void) {
    u_short temp_v0;

    if (D_80173310 == 2) {
        SetDispMask(1);
    }
    if (D_801D77D0 == 0) {
        temp_v0 = D_80173310;
        D_80173310 = temp_v0 + 1;
        if (temp_v0 >= 0xD3U) {
            D_801D34F8 = 0x1B;
        }
    }
    banner_draw(D_80173310);
}
