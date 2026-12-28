/* 0x80026CA8: Car: velocity (speed +0xA0 at angle +0xA8) plus +0xA4 along the heading +0x24 -> new speed (isqrt) and angle (atan2_angle) */
/* From rr-decomp src/fn/func_80026CA8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[0x24]; s32 a; u8 pad2[0xA0 - 0x28]; s32 r; s32 d; s32 b; } Obj;
s32 rsin(s32);
s32 rcos(s32);
s32 isqrt(s32);
s32 atan2_angle(s32, s32);
void car_velocity_combine(Obj *p)
{
    VECTOR v; s32 t;
    v.vx = (rsin(p->b) * p->r) / 4 + rsin(p->a) * p->d;
    v.vz = (rcos(p->b) * p->r) / 4 + rcos(p->a) * p->d;
    t = rsin(p->b) * rsin(p->a) + rcos(p->b) * rcos(p->a);
    p->r = isqrt(p->r * p->r + p->d * p->d + (p->r * 2 * p->d * (t / 4096)) / 4096) >> 6;
    p->b = 0x400 - atan2_angle(v.vx, v.vz);
}
