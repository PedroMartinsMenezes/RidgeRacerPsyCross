/* 0x8003F0C0: Sound: one {voice, volume, pitch} loop: volume clamped 0..127 (0 while D_801D77D0, the race-halted flag) to sfx_set_volume, pitch to sfx_set_pitch */
/* From rr-decomp src/fn/func_8003F0C0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_801D77D0;
void sfx_set_volume(s32, s32, s32); void sfx_set_pitch(s32, s32);
void sound_loop_apply(s16 *p) {
    s32 v;
    if (p[0] >= 0) {
        if (D_801D77D0) {
            sfx_set_volume(p[0], 0, 0);
        } else {
            v = p[1];
            if (v < 0) v = 0;
            if (v >= 0x80) v = 0x7F;
            sfx_set_volume(p[0], v, v);
            if (v > 0) sfx_set_pitch(p[0], p[2]);
        }
    }
}
