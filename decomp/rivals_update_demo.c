/* 0x80025C98: Rivals (guessed: the cars driving by themselves behind the music select screen): each car of the 12 in state 0x25 runs the rival update chain (rival_demo_stop_check when +0x5C == -3, rival_track_lookahead, rival_traffic_check, rival_lane_update, rival_steer, rival_speed_update, rival_roll_update, rival_move, rival_jump_update) with target speed 0xA00 */
/* From rr-decomp src/fn/func_80025C98.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 h0; u8 _2[0x56]; s32 w58; u8 _5c[0x9A - 0x5C]; s16 h9A; s16 h9C; u8 _9e[0xAA - 0x9E]; s16 hAA; u8 _ac[0xE0 - 0xAC]; s32 wE0; u8 _e4[0x114 - 0xE4]; } Car;
extern Car D_801E9250[];
void rival_demo_stop_check(Car *, s32); void rival_track_lookahead(Car *); void rival_traffic_check(Car *, s32); void rival_lane_update(Car *, s32);
void rival_steer(Car *); void rival_speed_update(Car *, s32); void rival_roll_update(Car *); void rival_move(Car *); void rival_jump_update(Car *);
void rivals_update_demo(void) {
    s16 i;
    Car *p = D_801E9250;
    for (i = 0; i < 12; i++, p++) {
        p->w58 = 1;
        p->h9C = 1;
        p->hAA = 0;
        if (p->h0 == 0x25) {
            if (p->h9A == -3) rival_demo_stop_check(p, i);
            rival_track_lookahead(p);
            rival_traffic_check(p, i);
            p->wE0 = 0xA00;
            rival_lane_update(p, i);
            rival_steer(p);
            rival_speed_update(p, i);
            rival_roll_update(p);
            rival_move(p);
            rival_jump_update(p);
        }
    }
}
