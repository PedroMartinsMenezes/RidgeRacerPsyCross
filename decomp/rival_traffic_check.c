/* 0x800217F4: Rivals: the cars around this one (distance, side) for overtaking and avoiding */
/* From rr-decomp src/fn/func_800217F4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned int u32;
typedef struct {
    s16 flag; s16 p0[3]; s32 pos;
    u8 p1[0x96 - 0xC]; s16 front, back, h9A;
    u8 p2[0xA2 - 0x9C]; s16 hA2;
    u8 p3[0xD8 - 0xA4]; s32 D8; s32 pDC; s32 E0;
    u8 p4[0x114 - 0xE4];
} Car;
extern Car D_801E9250[];
extern s16 D_8007C210, D_801D77B8;
extern s32 D_8007C260;
void rival_traffic_check(Car *car, s16 self)
{
    s16 back = -1, front = -1, st = 0, i;
    s32 best = 500, bestb = -200, len, half, d;

    if (D_8007C210 >= 3) {
        len = 0x17000;
        half = 0xB800;
    } else {
        len = 0x10000;
        half = 0x8000;
    }
    for (i = 0; i < 12; i++) {
        if (self == i)
            continue;
        if (!D_801E9250[i].flag)
            continue;
        if (D_801D77B8 == 0) {
            d = car->pos - D_801E9250[i].pos;
            if (d < -0xF000)
                d += len;
        } else if (D_801D77B8 == 1) {
            d = D_801E9250[i].pos - car->pos;
            if (d < -0xF000)
                d += len;
        }
        if ((u32)(d - 1) < 0x1F3 && d < best) {
            best = d;
            front = i;
            if (best < 350 && car->back != front)
                st = 1;
        }
    }
    for (i = 0; i < 12; i++) {
        if (!car->flag)
            continue;
        if (D_801D77B8 == 0) {
            d = car->pos - D_801E9250[i].pos;
            if (d > 0xF000)
                d = len - d;
        } else if (D_801D77B8 == 1) {
            d = D_801E9250[i].pos - car->pos;
            if (d > 0xF000)
                d = len - d;
        }
        if (self == i)
            continue;
        if (!D_801E9250[i].flag)
            continue;
        if ((u32)(d + 199) < 199 && d > bestb) {
            bestb = d;
            back = i;
        }
    }
    car->D8 = 500;
    if (D_801D77B8 == 0) {
        d = car->pos - D_8007C260;
        if (d >= 0)
            d = d >= half ? d - len : d;
        else
            d = half >= -d ? d : len + d;
        car->E0 = d;
    } else if (D_801D77B8 == 1) {
        d = D_8007C260 - car->pos;
        if (d >= 0)
            d = d >= half ? d - len : d;
        else
            d = half >= -d ? d : len + d;
        car->E0 = d;
    }
    if ((u32)(d - 1) < 0x1F3) {
        if (front == -1) {
            front = 12;
            st = 1;
        } else if (d < 275) {
            front = 12;
            st = 3;
        }
    } else if ((u32)(d + 199) < 200) {
        if (back == -1) {
            back = 12;
            st = 2;
        } else if (d < bestb) {
            back = 12;
            st = st == 0 ? 2 : 1;
        }
    }
    if (car->h9A != -3) {
        if (front == -1)
            car->D8 = bestb;
        else
            car->D8 = best;
    }
    car->front = front;
    car->back = back;
    if (car->hA2 >= 0)
        car->hA2 = st;
}
