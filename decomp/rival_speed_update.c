/* 0x80022F88: Rivals: the target speed by state (rival_speed_base) and catch-up against the player (rival_catch_up) */
/* From rr-decomp src/fn/func_80022F88.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef struct {
    u8 p0[0x30]; s32 w30;
    u8 p1[0x3C - 0x34]; s16 h3C, h3E;
    u8 p2[0x42 - 0x40]; s16 h42;
    u8 p3[0x4A - 0x44]; s16 h4A;
    u8 p4[0x52 - 0x4C]; s16 h52;
    u8 p5[0x60 - 0x54]; s32 w60;
    u8 p6[0x6C - 0x64]; s32 w6C, w70;
    u8 p7[0x88 - 0x74]; s32 w88;
    u8 p8[0xA0 - 0x8C]; s32 wA0, wA4, wA8;
    u8 p9[0xB4 - 0xAC]; u32 wB4; s32 wB8;
} Sub;
typedef struct {
    s16 h0;
    u8 p0[0x58 - 2];
    Sub s;
} Car;
typedef struct {
    s16 h0;
    u8 p0[0xA2 - 2]; s16 hA2;
    u8 p1[0xFC - 0xA4]; s32 wFC;
    u8 p2[0x108 - 0x100]; s32 w108;
    u8 p3[0x114 - 0x10C];
} CarA;
extern Car D_801E9250[];
extern s16 D_8007C250, D_8007C210, D_801D35D0;
extern u16 D_801D34F8;
void rival_speed_base(Car *, s32 *, s32 *);
void rival_catch_up(Car *, s32 *, s32 *);

void rival_speed_update(Car *car, s16 idx)
{
    s32 spd;
    s32 acc;
    Sub *s;
    s32 t, a, b, d, n, m, u, w;

    s = &car->s;
    if (((CarA *)car)->hA2 == -1)
        acc = ((CarA *)car)->w108;
    else
        acc = ((CarA *)car)->wFC;
    m = s->h4A;
    if (m == 1) {
        spd = s->wB4;
        if (s->h3E == 12 && s->h52 == m)
            spd = s->wB4 / 10 + s->wB4;
    } else if (m == 2) {
        t = s->wB8;
        spd = t;
        if (D_8007C250 == 1 && s->h52 == D_8007C250)
            spd = t + t / 14;
    } else if (m == 3) {
        acc = s->wA8;
        if (s->h3E >= 0) {
            u = D_801E9250[s->h3E].s.w30;
            spd = u + u / 15;
            if (s->wA0 < spd)
                spd = s->wA0;
            if (spd < 0x230)
                spd = 0x230;
        } else
            spd = s->w30 * 8 / 10;
    } else if (m == 4) {
        acc = s->wA8;
        if (s->h3E >= 0) {
            w = D_801E9250[s->h3E].s.w30;
            w -= w / 10;
            spd = w;
        } else
            spd = s->w30 * 8 / 10;
        if (spd < 0x230)
            spd = 0x230;
    } else if (m == -1) {
        if (car->h0 == 0x25)
            spd = 0x4B0;
        else {
            t = s->wA0;
            spd = t;
            if (idx >= 3)
                spd = t + t * (20 - idx) / 100;
        }
    } else if (m == 0) {
        spd = s->wA0;
        if (s->w88 < -0xA00)
            spd = spd * 80 / 100;
        if (spd < s->w30)
            acc = s->wA8;
    } else {
        spd = 0;
        acc = s->wA8 / 20;
    }
    if (car == &D_801E9250[11]) {
        acc = s->wA4;
        rival_speed_base(car, &spd, &acc);
    }
    if (D_801D34F8 != 0x1A && car == &D_801E9250[0]) {
        acc = s->wA4;
        if (s->w60 == 0)
            rival_catch_up(car, &spd, &acc);
        else {
            spd = s->w60;
            if (s->w60 < spd)
                acc = s->wA8;
            else
                acc = s->wA4;
        }
    }
    if (s->h4A != -1 && s->h3C != 0 && s->w30 > 0x280) {
        acc = s->wA8;
        n = 9;
        if (s->h42 >= 0 && s->h42 != 12)
            n = 16;
        if (idx == 0 && D_8007C210 == 4 && D_801D35D0 == 1)
            n = 9;
        a = s->w6C;
        b = 0x800 - s->w70;
        if (b < a) {
            if (a - b > 0x800)
                b += 0x1000;
        } else if (b - a > 0x800)
            a += 0x1000;
        d = a - b;
        if (d <= 0)
            d = b - a;
        spd -= spd / 100 * (d / n);
    }
    if (acc > 0) {
        if (s->w30 < spd)
            s->w30 += acc;
    } else if (acc < 0) {
        if (s->w30 > spd)
            s->w30 += acc;
    }
    if (s->w30 < 0)
        s->w30 = 0;
    if (s->h4A == 4 && s->w30 < 0x208)
        s->h4A = 0;
}
