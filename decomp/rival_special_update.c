/* 0x80024F54: Rivals: the special state machine of car index 11 */
/* From rr-decomp src/fn/func_80024F54.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {            /* the physics state at +0x58 */
    u8  _00[0x30];
    s32 w30;                /* +0x88 of the car */
    u8  _34[0x42 - 0x34];
    s16 h42;
    s16 h44;
    u8  _46[4];
    s16 h4A;
    u8  _4C[0x56 - 0x4C];
    s16 h56;
} Phys;
typedef struct {
    u8  _00[0xC];
    s32 side;               /* +0x0C */
    u8  _10[0x88 - 0x10];
    s32 x88;
    u8  _8C[0x9A - 0x8C];
    s16 state;              /* +0x9A */
    u8  _9C[0xA2 - 0x9C];
    s16 hA2;
    u8  _A4[2];
    s16 hA6;
    u8  _A8[0xAE - 0xA8];
    s16 special;            /* +0xAE: the black car's script step */
    s32 side_kept;          /* +0xB0 */
    u8  _B4[0xE0 - 0xB4];
    s32 xE0;
} Rival;

/* the black car (rival 11): its scripted moves */
void rival_special_update(Rival *r) {
    Phys *s = (Phys *)((u8 *)r + 0x58);
    if (r->special == 1) {
        r->side_kept = r->side;
        if (r->xE0 > 0x600 && r->hA2 == -2) {
            r->state = -1;
            r->hA2 = -1;
        }
        if (s->w30 > 0x640 && s->h4A == -1) {
            s->h4A = 0;
        }
        if (s->h44 == 2) {
            s->h56 = 2;
            s->h4A = -2;
            s->h42 = -3;
        }
    } else if (r->special == 2) {
        if (r->xE0 > 0x400) {
            r->special = 3;
            r->hA6 = 0;
            r->hA2 = -1;
        }
    } else if (r->special == 3) {
        if (r->x88 >= 0x280) {
            r->state = -3;
            r->special = 0;
            r->hA2 = 0;
            r->state = -1;
        }
    }
}
