/* 0x80028294: Car handling state 3 (guessed: spin / crash slide): velocity cut to a quarter, countdown D_8012CFF0 against throttle and brake */
/* From rr-decomp src/fn/func_80028294.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[0x70]; s16 grip; } Phys;
typedef struct {
    u8 pad[0x24]; s32 ang;
    u8 pad1[0x58 - 0x28];
    union { Phys ph; struct { u8 pad2[0x60 - 0x58]; s32 vx; s32 pad3; s32 vz; u8 pad4[0xA0 - 0x6C]; s32 spd; s32 pad5; s32 dir; s32 steer; s32 pad6; s32 slide; u8 pad7[0xC8 - 0xB8]; s16 grip; s16 wear; } c; } u;
} Car;
extern s32 D_8012CFF0, D_801D7EC0;
extern s16 D_801D9060, D_801D3572, D_801D3574;
s32 angle_diff(s32, s32);
void car_velocity_combine(Car *);
s32 rsin(s32);
s32 rcos(s32);
s32 rand(void);
void car_handle_spin(Car *car)
{
    VECTOR v;
    s32 s, c, w;
    Phys *q = &car->u.ph;
    car->ang += angle_diff(car->ang, car->u.c.steer) / 5;
    car_velocity_combine(car);
    s = rsin(car->ang);
    c = rcos(car->ang);
    car->u.c.vx = rsin(car->u.c.dir) * car->u.c.spd / 256;
    car->u.c.vz = rcos(car->u.c.dir) * car->u.c.spd / 256;
    v.vx = (c * car->u.c.vx - s * car->u.c.vz) / 4096;
    v.vz = (s * car->u.c.vx + c * car->u.c.vz) / 4096;
    car->u.c.vx = s * v.vz / 4096 / 4;
    car->u.c.vz = c * v.vz / 4096 / 4;
    if (D_8012CFF0 > 10) {
        D_8012CFF0 -= car->u.c.wear;
        w = car->u.c.grip + 8;
        D_8012CFF0 -= w;
        if (D_8012CFF0 <= 0)
            car->u.c.slide = 0;
        D_801D7EC0 = (rand() & 3) * w / 256;
    } else {
        car->u.c.slide = 0;
        D_801D7EC0 = 0;
    }
    if (D_801D9060 == 2) {
        D_801D3572 = (0x60 - (D_8012CFF0 & 0x1F) * 2) * q->grip / 256;
        D_801D3574 = 0x1A80;
    }
}
