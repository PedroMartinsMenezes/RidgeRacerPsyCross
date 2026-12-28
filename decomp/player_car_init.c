/* 0x8001AA60: Car: (car) the player car at the start: state 1, the start position and heading (extended course or not), the track position (0x9FB1 / 0x10FB1 on the extended courses), the car type's parameters from D_800593B0 (12 bytes each), car_init_flags_clear */
/* From rr-decomp src/fn/func_8001AA60.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s16 h0, h2, h4, h6, pad[2]; } Spec;
typedef struct { s32 a, b, c, d, e; } Gear;
typedef struct {
    u8 p0[8]; s32 x8, xC, x10; u8 p14[4]; s32 x18, x1C, x20; u8 p24[4];
    s16 h28, h2A; s32 x2C, x30, x34; u8 p38[4]; s32 x3C, x40, x44, x48; u8 p4C[4];
    s32 x50, x54, x58, x5C; s16 h60; u8 p62[10]; s16 h6C, h6E; u8 p70[6]; s16 h76;
    s32 x78; s16 h7C, h7E, h80, h82; s32 x84[5]; s32 x98[5];
} Phys;
typedef struct {
    s16 h0, h2; s32 x4, x8; u8 pC[4]; s32 x10, x14, x18; u8 p1C[4]; s32 x20, x24, x28;
    u8 p2C[0x14]; s32 x40; u8 p44[0x14]; Phys ph;
} Car;
extern s16 D_801733B8, D_8007C210;
extern Spec D_800593B0[];
extern s32 D_80072FF8[][4];
extern s32 D_80073018[], D_80073034[], D_80073050[];
extern Gear D_801D7EC8[];
extern s32 D_8007B1F0, D_801732F0, D_8012CF80, D_8012CF70, D_8012CFA8, D_8012CF88;
extern s32 D_8012CD98, D_801D7800, D_8007B1F8, D_8012CFF0, D_80173140, D_801D7E38, D_8012CFC0;
s32 car_init_flags_clear(); /* returns a value: the call sets $v0, so gcc emits a load-delay nop before jal */
void player_car_init(Car *car)
{
    Phys *q;
    Spec *sp;
    Gear *e;
    s32 i, a, k, t, j;
    s32 *g18, *g50;
    car->h0 = 1;
    car->x4 = 0;
    q = &car->ph;
    sp = &D_800593B0[car->h2];
    if (D_801733B8) {
        car->x10 = 0x5C98;
        car->x14 = -0xEF;
        car->x18 = 0x3826;
        car->x20 = 0x1F;
        car->x24 = 0x56A;
        car->x28 = 0;
        car->x8 = D_8007C210 < 3 ? 0x9FB1 : 0x10FB1;
    } else {
        car->x10 = 0x6935;
        car->x14 = 0x60;
        car->x18 = 0xA253;
        car->x20 = 0;
        car->x24 = 0x4B1;
        car->x28 = 0;
        car->x8 = 0x4400;
    }
    q->x78 = car->x8;
    car->x14 += 0x14;
    car->x40 = car->x14;
    q->x10 = 0; q->xC = 0; q->x8 = 0;
    q->x20 = 0; q->x1C = 0; q->x18 = 0;
    q->x48 = 0;
    q->h7E = 0; q->h7C = 0;
    q->h82 = 0; q->h80 = 0;
    q->h76 = -1;
    for (j = 0; j < 5; j++) {
        q->x98[j] = 0;
        q->x84[j] = 0;
    }
    q->x5C = 3;
    q->h2A = 1;
    q->x50 = q->x54 = car->x24;
    q->x2C = 0;
    q->x34 = 0;
    q->x58 = 0;
    q->x30 = 0;
    t = (sp->h0 << 3) * D_80072FF8[q->h28][D_8007C210 - 1] / 1000;
    D_8007B1F0 = 0;
    D_801732F0 = 0;
    D_8012CF80 = 0;
    D_8012CF70 = 0;
    D_8012CFA8 = 0;
    D_8012CF88 = 0;
    q->x44 = t;
    g18 = D_80073018;
    for (e = D_801D7EC8, i = 0; i < 7; i++, e++) {
        e->a = i * t / 6 + 1;
        e->b = sp->h2 * D_80073050[i] / 100;
        e->c = sp->h2 * D_80073034[i] / 100;
        if (i == 6)
            e->d = g18[6] * 10;
        else
            e->d = sp->h2 * g18[i] / 100;
        e->e = i * 0x140 + 0x1824;
    }
    q->x3C = sp->h4 * 14;
    q->x40 = sp->h6;
    car_init_flags_clear(i);
    q->h60 = 0;
    q->h6E = 0;
    q->h6C = 0;
    D_8012CD98 = 0;
    D_801D7800 = 0;
    D_8007B1F8 = 0;
    D_8012CFF0 = 0;
    D_80173140 = 0;
    D_801D7E38 = 40;
    D_8012CFC0 = 0;
}
