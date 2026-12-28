/* 0x80027F60: Car handling state 2 (guessed: pushed): like grip plus an outside velocity D_8007C4E8 at angle D_80173438 and a heading offset D_801D7E30 */
/* From rr-decomp src/fn/func_80027F60.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[0x5C]; s32 slide; u8 pad2[0x10]; s16 grip; } Phys;
typedef struct {
    u8 pad[0x24]; s32 ang;
    u8 pad1[0x58 - 0x28];
    union { Phys ph; struct { u8 pad2[0x60 - 0x58]; s32 vx; s32 pad3; s32 vz; u8 pad4[0xA0 - 0x6C]; s32 spd; s32 pad5; s32 dir; s32 steer; s32 pad6; s32 slide; u8 pad7[0xC4 - 0xB8]; s16 c4, c6; s16 grip; s16 wear; } c; } u;
} Car;
extern s32 D_801D7E30, D_80173438, D_8007C4E8, D_8007B1F0;
extern s16 D_801D3572;
s32 angle_diff(s32, s32);
void car_velocity_combine(Car *);
s32 rsin(s32);
s32 rcos(s32);
void car_handle_bumped(Car *car)
{
    VECTOR v;
    s32 s, c;
    Phys *q = &car->u.ph;
    car->ang += angle_diff(car->ang, car->u.c.steer) / 5;
    car_velocity_combine(car);
    s = rsin(car->ang);
    c = rcos(car->ang);
    car->u.c.vx = rsin(car->u.c.dir + D_801D7E30) * car->u.c.spd / 256;
    car->u.c.vz = rcos(car->u.c.dir + D_801D7E30) * car->u.c.spd / 256;
    v.vx = (c * car->u.c.vx - s * car->u.c.vz) / 4096;
    v.vz = (s * car->u.c.vx + c * car->u.c.vz) / 4096;
    car->u.c.vx = rsin(D_80173438) * D_8007C4E8 / 256 + s * v.vz / 4096;
    car->u.c.vz = rcos(D_80173438) * D_8007C4E8 / 256 + c * v.vz / 4096;
    if (car->u.c.c4 == 1 || car->u.c.c6 == 1)
        D_8007B1F0 = 0;
    else if (q->grip < 0x80)
        D_8007B1F0++;
    else
        D_8007B1F0 = 0;
    D_8007C4E8 = D_8007C4E8 * 31 / 32;
    D_801D7E30 = D_801D7E30 * 31 / 32;
    if (D_8007C4E8 == 0 && D_801D7E30 == 0)
        q->slide = 0;
    D_801D3572 = 0;
}
