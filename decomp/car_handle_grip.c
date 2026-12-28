/* 0x80026E7C: Car handling state 0 (grip): heading eased toward +0xAC, car_velocity_combine, velocity along the heading */
/* From rr-decomp src/fn/func_80026E7C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[0x3C]; s32 lim; u8 pad1[8]; s32 spd; u8 pad2[0x10]; s32 slide; u8 pad3[0x10]; s16 grip; } Phys;
typedef struct {
    u8 pad[0x24]; s32 ang;
    u8 pad1[0x58 - 0x28];
    union { Phys ph; struct { u8 pad2[0x60 - 0x58]; s32 vx; s32 pad3; s32 vz; u8 pad4[0x94 - 0x6C]; s32 lim; s32 x98; s32 pad8; s32 spd; s32 pad5; s32 dir; s32 steer; s32 pad6; s32 slide; u8 pad7[0xC4 - 0xB8]; s16 c4, c6; s16 grip; s16 wear; } c; } u;
} Car;
extern s32 D_8007B1F0, D_801732F0, D_8012CFE0, D_801D7E48;
extern s16 D_801733B8;
s32 angle_diff(s32, s32);
void car_velocity_combine(Car *);
s32 rsin(s32);
s32 rcos(s32);
s32 car_wrong_way(Car *);
void car_handle_grip(Car *car)
{
    VECTOR v;
    s32 s, c, t, r, n;
    Phys *q = &car->u.ph;
    car->ang += angle_diff(car->ang, car->u.c.steer) / 5;
    car_velocity_combine(car);
    s = rsin(car->ang);
    c = rcos(car->ang);
    car->u.c.vx = rsin(car->u.c.dir) * car->u.c.spd / 256;
    car->u.c.vz = rcos(car->u.c.dir) * car->u.c.spd / 256;
    v.vx = (c * car->u.c.vx - s * car->u.c.vz) / 4096;
    v.vz = (s * car->u.c.vx + c * car->u.c.vz) / 4096;
    car->u.c.vx = s * v.vz / 4096;
    car->u.c.vz = c * v.vz / 4096;
    if (car->u.c.c4 == 1) {
        t = car->u.c.spd * D_8007B1F0;
        D_8007B1F0 = 0;
        D_801732F0 = t;
        if (car->u.c.spd > 960 && car->u.c.lim < t) {
            car->u.c.slide = 1;
            r = 1000 - (car->u.c.x98 - 1000) * 8;
            if (r < 1000)
                r = 1000;
            D_8012CFE0 = -v.vx * r / 1000 * 2;
            D_801D7E48 = D_801733B8 ^ car_wrong_way(car);
        }
    } else if (car->u.c.grip < 0x80) {
        n = car->u.c.c6;
        if (n == 1) {
            t = (v.vx < 0 ? -v.vx : v.vx) * car->u.c.spd / 64;
            D_801732F0 = t;
            D_8007B1F0 = 0;
            if (q->spd > 320 && q->lim < t) {
                q->slide = n;
                D_8012CFE0 = -v.vx;
                D_801D7E48 = D_801733B8 ^ car_wrong_way(car);
            }
        } else {
            D_8007B1F0++;
        }
    } else {
        D_8007B1F0 = 0;
    }
}
