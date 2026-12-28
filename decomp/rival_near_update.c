/* 0x80022984: Rivals: +0x58 near flag from the distance to the player (+0xE0) with hysteresis at 0x2200 */
/* From rr-decomp src/fn/func_80022984.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 pad[0x58]; s32 s; u8 pad2[0xE0-0x5C]; s32 v; } Car;
void rival_near_update(Car *p, s16 m) {
    s32 a, b;
    a = p->v;
    b = a > 0 ? a : -a;
    a = b;
    if (m != 0 && m != 11) {
        if (p->s == 1) { if (a > 0x2200) p->s = 0; }
        else if (p->s == 0) { if (a < 0x2200) p->s = 1; }
    }
}

