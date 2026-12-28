/* 0x80022A58: Rivals: the pass-by sound when the player passes this car fast */
/* From rr-decomp src/fn/func_80022A58.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0x88]; s32 w88; u8 _8c[0x96 - 0x8C]; s16 h96; u8 _98[0xA2 - 0x98]; s16 hA2; s16 hA4; } Car;
extern s32 D_8007C2F8[];
void rival_pass_sound(Car *);
void rival_pass_sound_update(Car *p) {
    if (p->hA4 >= 0) {
        rival_pass_sound(p);
        return;
    }
    if (p->h96 == 12 && p->hA2 == 1 && D_8007C2F8[0] / 8 >= 151 && D_8007C2F8[0] / 8 < p->w88 / 8) {
        rival_pass_sound(p);
        return;
    }
    if (p->hA4 < -60 && p->h96 != 12) p->hA4 = -30;
}
