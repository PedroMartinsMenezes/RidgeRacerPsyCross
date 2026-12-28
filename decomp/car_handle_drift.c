/* 0x80027734: Car handling state 1 (drift): squeal volume / pitch from the slip angle (heading vs velocity), speed loss, aims with car_drift_aim */
/* From rr-decomp src/fn/func_80027734.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct {
    u8 p0[8]; s32 vx; s32 p1; s32 vz;
    u8 p2[0x1C - 0x14]; s32 w1C;
    u8 p3[0x2A - 0x20]; s16 h2A;
    u8 p4[0x44 - 0x2C]; s32 w44, spd, w4C, dir, w54, w58, w5C;
    u8 p5[0x72 - 0x60]; s16 h72;
} Phys;
typedef struct {
    u8 pad[0x24]; s32 ang;
    u8 pad1[0x58 - 0x28];
    union { Phys ph; struct { u8 pad2[0xA8 - 0x58]; s32 dir; } c; } u;
} Car;
extern s32 D_8012CFE0, D_801732F0, D_80173358, D_801D7E30, D_80173438, D_8007C4E8;
extern s16 D_801D3572[], D_801D3574[];
s32 angle_absdiff(s32, s32);
s32 angle_diff(s32, s32);
void car_drift_aim(Car *);
void car_velocity_combine(Car *);
s32 rsin(s32);
s32 rcos(s32);

void car_handle_drift(Car *car)
{
    VECTOR v;
    s32 a, d, s, c, t, u, w;
    Phys *q;
    s32 ang = car->ang, dir = car->u.c.dir;

    a = D_8012CFE0 < 0 ? -D_8012CFE0 : D_8012CFE0;
    q = &car->u.ph;
    d = angle_absdiff(ang, dir);
    D_801D3572[0] = d <= 0x200 ? d * 127 / 512 : 127;
    D_801D3574[0] = d <= 0x200 ? d * 3 / 2 + 0x1800 : 0x1B00;
    D_801D3572[0] = D_801D3572[0] * 60 / 100;
    if (d < 0x80 && a < 0x800)
        D_801732F0 -= (0x800 - a) * 4000 / 256;
    if (q->spd < 400)
        D_801732F0 -= (400 - q->spd) * 100;
    if (D_801732F0 > 0) {
        d = angle_diff(car->ang, q->w54) * 98 / 100;
        d = d * (D_80173358 + 0x800) / 2048;
        D_8012CFE0 += d * 16;
        if ((u32)(q->w1C + 0x7F) < 0xFF) {
            if (angle_absdiff(car->ang, q->dir) < 0x200) {
                D_8012CFE0 = D_8012CFE0 * 31 / 32;
                D_8012CFE0 = angle_diff(car->ang, q->dir) + D_8012CFE0;
            } else if (a < 0x800)
                D_8012CFE0 = d / 2 + D_8012CFE0;
        }
        if (D_8012CFE0 > 0x3600)
            D_8012CFE0 = 0x3600;
        if (D_8012CFE0 < -0x3600)
            D_8012CFE0 = -0x3600;
        car->ang += D_8012CFE0 / 256;
        D_801732F0 -= 0x40;
        t = angle_absdiff(car->ang, q->dir);
        D_801732F0 -= t * t / 16 / 4096;
        D_801732F0 -= (0x3600 - a) / 64;
        if (q->spd < q->w44 / 2)
            D_801732F0 -= (q->w44 / 2 - q->spd) / 8;
        D_801732F0 -= q->h72 * 4;
    } else {
        D_8012CFE0 = D_8012CFE0 * 15 / 16;
        if (a < 0x1000) {
            q->w58 = (u = (100 - (q->h2A - 1) * 4) * 10000) * q->spd / 100;
            D_801D7E30 = t = angle_diff(q->dir, car->ang);
            D_80173438 = q->dir;
            q->dir = car->ang;
            w = t < 0 ? -t : t;
            if (w > 0x400)
                w = 0x800 - w;
            w = w * w;
            D_8007C4E8 = w * q->spd / 0x100000;
            q->spd = (0x100000 - w) * q->spd / 0x100000;
            q->w5C = 2;
        }
    }
    q->w54 = car->ang;
    car_drift_aim(car);
    d = angle_absdiff(car->ang, q->dir);
    if (d > 0x400)
        q->w4C = q->w4C / 2 + (u = (0x3600 - a) * 4) * q->w4C * (d - 0x400) / 1024 / 0x3600;
    else
        q->w4C = (0x200 - d) * q->w4C / 512;
    d = q->dir;
    car_velocity_combine(car);
    q->dir = d;
    s = rsin(car->ang);
    c = rcos(car->ang);
    q->vx = rsin(q->dir) * q->spd / 256;
    q->vz = rcos(q->dir) * q->spd / 256;
    v.vx = (c * q->vx - s * q->vz) / 4096;
    v.vz = (s * q->vx + c * q->vz) / 4096;
    q->vx = (c * v.vx + s * v.vz) / 4096;
    q->vz = (-s * v.vx + c * v.vz) / 4096;
}
