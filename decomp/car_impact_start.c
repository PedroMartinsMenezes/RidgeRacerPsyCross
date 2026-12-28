/* 0x80032F50: Car: (kind, car) an impact for 30 frames (D_801E91D0) of strength D_8012D8F8: 1 landing, 2 wall (angle x speed, random side), 3 / 4 car (speed / 8), 5 fixed */
/* From rr-decomp src/fn/func_80032F50.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
/* jtbl: jtbl_8001071C */
typedef struct { u8 _0[8]; s32 w8; u8 _c[0x24 - 0xC]; s32 w24; u8 _28[0xA0 - 0x28]; s32 wA0; u8 _a4[0xBA - 0xA4]; s16 hBA; } Car;
extern s32 D_8012D900, D_801E91D0, D_8012D8F8;
s32 track_heading_at(s32); s32 angle_absdiff(s32, s32); s32 rand(void);
void car_impact_start(s32 type, Car *p) {
    s32 a;
    D_8012D900 = type;
    switch (type) {
    case 1:
        D_801E91D0 = 30;
        D_8012D8F8 = p->hBA * 8;
        break;
    case 2:
        a = angle_absdiff(track_heading_at(p->w8), p->w24);
        if (a > 0x400) a = 0x800 - a;
        D_8012D8F8 = a * p->wA0 / 2048 / 2;
        D_801E91D0 = 30;
        if (rand() & 0x80) D_8012D8F8 = -D_8012D8F8;
        break;
    case 3:
        D_8012D8F8 = p->wA0 / 8;
        D_801E91D0 = 30;
        break;
    case 4:
        D_8012D8F8 = p->wA0 / 8;
        D_801E91D0 = 30;
        break;
    case 5:
        D_8012D8F8 = 200;
        D_801E91D0 = 30;
        break;
    }
}
