/* 0x800229F4: Rivals: plays sfx 8 once and counts 120 frames, then a pause */
/* From rr-decomp src/fn/func_800229F4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 pad[0xA4]; s16 t; } Car;
void sfx_start(s32);
void rival_pass_sound(Car *p) {
    s16 v;
    if (p->t == 0) sfx_start(8);
    v = p->t;
    if (v <= 0) p->t = v + 1; else if (v < 120) p->t = v + 1; else p->t = -150;

}
