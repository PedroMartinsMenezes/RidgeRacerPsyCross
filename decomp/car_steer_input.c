/* 0x8001C0E4: Car: steering (+0x58+0x1C): digital pad left / right ramps by 0x500 (swapped on the mirrored course), NeGcon twist, demo (D_801D9060 == 4) steers along the track heading */
/* From rr-decomp src/fn/func_8001C0E4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef struct { u8 pad[0x1C]; s32 steer; u8 pad2[0x40]; s16 h60; } Phys;
typedef struct {
    s32 pad[2]; s32 pos; s32 x0C; s32 pad2[5]; s32 ang; s32 x28;
    u8 pad3[0x58 - 0x2C];
    union { Phys ph; struct { u8 pad4[0x74 - 0x58]; s32 x74; u8 pad5[0xA0 - 0x78]; s32 spd; } c; } u;
} Car;
extern s16 D_801D9060, D_801733B8, D_801D7778, D_801D777A, D_801D35BC, D_801733D0;
extern u8 D_801D35A9;
extern u16 D_801D35AA;
extern s32 D_8012D088, D_8012CD98;
extern s16 D_800771CC[];
s32 track_heading_at(s32);
s32 angle_diff(s32, s32);
s32 rcos(s32);
void car_steer_input(Car *car)
{
    Phys *q = &car->u.ph;
    s32 t, d, w, v, l, r;
    if (D_801D9060 >= 2) {
        if (D_801D9060 == 4) {
            if (D_801733B8)
                t = track_heading_at(car->pos + 0xC0) + 0x800;
            else
                t = track_heading_at(car->pos - 0x100);
            d = angle_diff(car->ang, t) * 32;
            t = (0x1000 - rcos(car->x0C * 2)) * 4;
            if (car->x0C > 0)
                t = -t;
            t += d;
            if (t < -0x1000)
                t = -0x1000;
            if (t > 0x1000)
                t = 0x1000;
            q->steer = t;
            D_8012CD98 = t / 128;
            goto end;
        }
        if (D_801D35A9 == 0x41) {
            if (D_8012D088) {
                r = D_801D35AA & D_801D7778;
                l = D_801D35AA & D_801D777A;
            } else {
                l = D_801D35AA & D_801D7778;
                r = D_801D35AA & D_801D777A;
            }
            if (l) {
                if (q->steer > 0)
                    q->steer = 0;
                else if (q->steer >= -0xFFF)
                    q->steer -= 0x500;
                D_8012CD98 -= 6;
            } else if (r) {
                if (q->steer < 0)
                    q->steer = 0;
                else if (q->steer < 0x1000)
                    q->steer += 0x500;
                D_8012CD98 += 6;
            } else {
                q->steer /= 2;
            }
            if (D_8012CD98)
                D_8012CD98 = D_8012CD98 * 7 / 8;
            goto end;
        }
        if (D_801D35A9 == 0x23) {
            car->u.c.x74 = D_801D35BC * 3 * 2048 / D_800771CC[D_801733D0];
            if (D_8012D088)
                car->u.c.x74 = -car->u.c.x74;
            D_8012CD98 = car->u.c.x74 / 128;
            goto end;
        }
    }
    D_8012CD98 = 0;
    car->u.c.x74 = 0;
end:
    if (q->h60) {
        q->steer /= 4;
        D_8012CD98 = q->steer / 128;
    }
    if (car->u.c.spd < 800)
        D_8012CD98 = D_8012CD98 * car->u.c.spd / 800;
    car->x28 = D_8012CD98;
}
