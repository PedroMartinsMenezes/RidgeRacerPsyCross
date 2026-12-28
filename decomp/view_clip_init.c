/* 0x80012578: Render: psyq_800439D8(0x1F8000B0, 352, 272, 320, 0, 0x10000): the clip / screen limits in the scratchpad for the projection H 320 (from game_init) */
#include "rr.h"

int psyq_800439D8();

void view_clip_init(void) {
    psyq_800439D8(0x1F8000B0, 0x160, 0x110, 0x140, 0, 0x10000);
}
