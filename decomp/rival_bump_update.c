/* 0x80024094: Rivals: after a contact, speed cut 1/50 a frame for 20 frames */
/* From rr-decomp src/fn/func_80024094.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0xC]; s32 wC; u8 _10[0x44 - 0x10]; s16 h44; u8 _46[0x88 - 0x46]; s32 w88; u8 _8c[4]; s16 h90, h92, h94; u8 _96[4]; s16 h9A; u8 _9c[0xBC - 0x9C]; s32 wBC; } Car;
extern s32 D_801D7E78, D_8007C264;
void rival_bump_update(Car *p) {
    s32 pad;
    s32 k, d;
    k = 2;
    if (p->h90 == 1) k = 3;
    if (p->h92 > 0) {
        p->w88 -= p->w88 / 50;
        k *= p->h92;
        p->h92--;
    } else {
        p->h44 = 0;
        p->h92 = 20;
    }
    if (!D_801D7E78) k = 0;
    if (p->h94 == -1) p->wBC = k + p->wBC;
    else if (p->h94 != 1 && p->wC > D_8007C264) p->wBC = k + p->wBC;
    else p->wBC -= k;
    if (p->h9A >= 0) p->h9A = -1;
}
