#include "rr.h"

/* 0x800202A0: "TIME nn" -- the race time (1/30 s) in seconds, clamped to 99. */
void hud_draw_time(int time)
{
    int colour;

    if (time < 0) time = 0;
    time = time / 30;
    if (time >= 100) {
        time = 99;
        colour = 0x80;
    } else {
        colour = 0x7F;
        if (time < 10) colour = 0x81;
    }
    hud_draw_sprite(88, 16, time / 10, colour);
    hud_draw_sprite(112, 16, time % 10, colour);
}
