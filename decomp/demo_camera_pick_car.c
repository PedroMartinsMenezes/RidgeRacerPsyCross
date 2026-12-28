/* -O0 */
/* 0x8003CAB0: Camera (guessed): (mask, car) every (mask + 1) frames picks a random car 0..10 of the rival table and returns it when tex_bank_level of its model (+8) matches the current car's (so the swap needs no texture reload), else keeps the current one; music_select_update follows the car it returns (also called @8003D4CC) */
/* From rr-decomp src/fn/func_8003CAB0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 w; u8 _4[0x114 - 4]; } CarW;
extern u16 D_80173310; extern CarW D_801E9258[];
s32 rand(void); s32 tex_bank_level(s32);
s32 demo_camera_pick_car(s32 mask, s32 n) {
    s32 r;
    if (!(D_80173310 & mask)) {
        r = (rand() & 0x7FFF) % 11;
        if (tex_bank_level(D_801E9258[n].w) == tex_bank_level(D_801E9258[r].w)) return r;
    }
    return n;
}
