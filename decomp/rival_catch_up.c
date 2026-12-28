/* 0x80022C40: Rivals: target speed raised or lowered by the race order and distance against the player (lap D_8007C32C) */
/* From rr-decomp src/fn/func_80022C40.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { u8 pad[0x88]; s32 x88; u8 pad1[0x10]; s16 lap; u8 pad2[0xC]; s16 hAA; u8 pad3[0xC]; s32 B8; u8 pad4[0x24]; s32 dist; u8 pad5[0x14]; s32 F8, FC, x100; u8 pad6[8]; s32 x10C; } Car;
extern s16 D_801D35D0, D_8007C32C, D_8007C210;
extern s32 D_8007C2F4;
void rival_catch_up(Car *car, s32 *spd, s32 *acc)
{
    s32 lim, v, n;
    if (car->hAA != 2) {
        lim = 0x800;
        if (D_801D35D0 == 0)
            lim = D_8007C32C * 3 * 256;
        if ((car->lap == D_8007C32C && lim < car->dist) || car->lap < D_8007C32C) {
            *spd = car->x10C / 100 + car->x10C;
            *acc = car->FC;
        } else if ((car->lap == D_8007C32C && car->dist < -0x600) || D_8007C32C < car->lap) {
            v = *spd;
            if (car->F8 < v)
                v = car->F8;
            *spd = v * 8 / 10;
            if (car->x88 < *spd)
                *acc = car->FC;
            else
                *acc = car->x100;
        }
        car->B8 = 0;
    } else {
        if (car->dist > 0) {
            *spd = D_8007C2F4 - D_8007C2F4 * 3 / 100;
            if (*spd < car->x88)
                *acc = car->x100;
        } else {
            *spd = D_8007C2F4 - D_8007C2F4 * 13 / 100;
            if (*spd < car->x88)
                *acc = car->x100;
        }
        car->B8 = *spd;
    }
    if (D_801D35D0 == 0) {
        n = 3;
        if (D_8007C210 == 1)
            n = 2;
        if (D_8007C32C == n) {
            if (*spd > car->F8) {
                if ((*spd = car->F8) < car->x88)
                    *acc = car->x100;
            }
            if (car->B8)
                car->B8 = D_8007C2F4 * 9 / 10;
        }
    }
}
