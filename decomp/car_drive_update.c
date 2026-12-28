/* 0x80019CF4: Car: throttle / brake from the pad or the NeGcon analog buttons, engine and speed, then the handling of the car's state +0xB4: 0 car_handle_grip, 1 car_handle_drift, 2 car_handle_bumped, 3 car_handle_spin; sets the tyre-squeal loop (0x801D3570) */
/* From rr-decomp src/fn/func_80019CF4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
/* jtbl: jtbl_80010108 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef short s16;
typedef struct {
    u8 p0[0x2C]; s32 rpm;
    u8 p1[0x40 - 0x30]; s32 w40;
    u8 p2[0x48 - 0x44]; s32 spd, w4C, dir;
    u8 p3[0x58 - 0x54]; s32 w58, type;
    s16 h60;
    u8 p4[0x6C - 0x62]; s16 h6C, h6E, g70, g72;
} Phys;
typedef struct {
    u8 pad[0x24]; s32 ang;
    u8 pad1[0x58 - 0x28];
    union { Phys ph; struct { u8 p0[0x82 - 0x58]; s16 idx; u8 p1[0xC8 - 0x84]; s16 C8, CA; } c; } u;
} Car;
typedef struct { s32 a, b, c, d, e; } Eng;
extern Eng D_801D7EC8[];
extern s16 D_801D9060, D_801D3572, D_801D3574, D_8012D8D0;
extern s16 D_801D7778[];
typedef struct { u8 st, id; u16 btn; u8 p[6]; s16 an[3]; } Pad;
extern Pad D_801D35A8;
extern s32 D_8012CD20, D_8007B1F8, D_8007B1A8, D_801D9038, D_80173140, D_80077140, D_8012CF78;
extern s32 D_80173358, D_8012CFF0, D_8012CFC0;
s32 angle_absdiff(s32, s32);
void car_handle_grip(Car *);
void car_handle_drift(Car *);
void car_handle_bumped(Car *);
void car_handle_spin(Car *);
s32 rand(void);
void car_drive_update(Car *car)
{
    Phys *q = &car->u.ph;
    Eng *e = &D_801D7EC8[car->u.c.idx];
    s32 buf[8];
    s32 a;
    s32 d, s0, s2, x, y, r;

    if (D_801D9060 != 4 && D_8012CD20 >= 30) {
        if (D_801D35A8.id == 0x41) {
            car->u.c.C8 = ((D_801D35A8.btn & D_801D7778[2]) != 0) << 8;
            car->u.c.CA = ((D_801D35A8.btn & D_801D7778[3]) != 0) << 8;
            if (car->u.c.C8 >= 0x80) {
                if (D_8007B1F8 > 0)
                    D_8007B1F8 -= 25;
            } else if (D_8007B1F8 < 0x100)
                D_8007B1F8 += 25;
        } else if (D_801D35A8.id == 0x23) {
            car->u.c.C8 = ((D_801D35A8.btn & D_801D7778[10]) != 0) << 8;
            car->u.c.CA = ((D_801D35A8.btn & D_801D7778[11]) != 0) << 8;
            switch (D_8012D8D0) {
            case 0:
            case 1:
                q->g70 = (D_801D35A8.an[0] << 8) / 106;
                q->g72 = (D_801D35A8.an[1] << 8) / 106;
                break;
            case 2:
            case 3:
                q->g72 = (D_801D35A8.an[0] << 8) / 106;
                q->g70 = (D_801D35A8.an[1] << 8) / 106;
                break;
            case 4:
                q->g72 = (D_801D35A8.an[2] << 8) / 106;
                break;
            case 5:
                q->g72 = (D_801D35A8.an[2] << 8) / 106;
                q->g70 = (D_801D35A8.an[1] << 8) / 106;
                break;
            case 6:
            case 7:
                break;
            }
            D_8007B1F8 = 0x100 - q->g70;
        } else {
            car->u.c.CA = 0;
            car->u.c.C8 = 0;
            D_8007B1F8 = 0x100;
        }
    } else {
        car->u.c.CA = 0;
        car->u.c.C8 = 0;
        D_8007B1F8 = 0x100;
    }
    if (q->h60) {
        a = q->g70;
        q->g72 = 0;
        q->g70 = 0;
    }
    if (q->h6C == 0) {
        if (q->g70 >= 0x85)
            q->h6C = 1;
    } else if (q->h6C == 1)
        q->h6C = 2;
    else if (q->g70 < 0x7C)
        q->h6C = 0;
    if (q->h6E == 0) {
        if (q->g72 >= 0x85)
            q->h6E = 1;
    } else if (q->h6E == 1)
        q->h6E = 2;
    else if (q->g72 < 0x7C)
        q->h6E = 0;
    if (q->h60)
        q->g70 = a;

    D_8007B1A8 = q->rpm - 8000;
    if (D_8007B1A8 < 0)
        D_8007B1A8 = 0;
    D_8007B1A8 /= 8;
    D_8007B1A8 = q->g70 + D_801D9038 / 32768 + D_8007B1A8;
    if (D_8007B1A8 < 0)
        D_8007B1A8 = 0;
    if (D_8007B1A8 > 0x100)
        D_8007B1A8 = 0x100;
    if (D_80173140 < D_8007B1A8)
        D_80173140 -= (D_80173140 - D_8007B1A8) / 8;
    else
        D_80173140 -= (D_80173140 - D_8007B1A8) / 16;

    d = 380 - q->g70 * 100 / 256;
    d += q->g72 * 100 / 256;
    if (q->type == 1)
        D_80077140 = ((x = d + 400) + D_80077140) / 2;
    else
        D_80077140 = (d * q->w40 / 1000 + D_80077140) / 2;

    d = q->rpm * e->a - q->w58;
    D_8012CF78 += d < 0 ? -d : d;
    s0 = 0;
    if (d <= 0)
        D_801D9038 -= d;
    if (D_8012CF78 > 0) {
        D_8012CF78 -= 0x40000;
        if (D_8012CF78 < 0)
            D_8012CF78 = 0;
    }
    if (D_801D9038 > 0)
        D_801D9038 -= 0x10000;
    if (q->type == 1)
        s0 = d / 256 / 16;
    else if (d >= -12499) {
        if (d > 100000)
            s0 = d / 256 * 70 / 100 / 2;
    } else
        s0 = (x = d) / 256 / 4 / 2;

    if (q->rpm < 5000) {
        x = e->b;
        y = e->c * q->rpm;
        y += (5000 - q->rpm) * x;
    } else {
        y = (q->rpm - 5000) * e->d;
        x = e->c;
        y += (10000 - q->rpm) * x;
    }
    x = y / 50000;
    if (x < 0)
        x = 0;

    if (D_801D9060 >= 2) {
        if (q->h60 == 0)
            s0 += q->rpm / 256;
        s2 = x * q->g70 / 256;
        s0 += q->g72 * q->rpm / 256 / 32;
        if (D_8012CD20 < 30)
            s0 += q->rpm / 16;
    } else {
        s2 = (q->g70 - 77) * 666 / 256;
        if (q->rpm > 9200)
            s0 += q->rpm - 9200;
    }

    D_80173358 = angle_absdiff(car->ang, q->dir);
    if (D_80173358 > 0x400)
        D_80173358 = 0x800 - D_80173358;
    s0 += D_80173358 / 256;
    if (D_801D9060 == 2 && q->type == 3)
        s0 += (D_8012CFF0 & 0x1F) << 5;
    if (D_8012CFC0 > 0) {
        s0 += 200 + D_8012CFC0 * 20;
        D_8012CFC0--;
    }
    q->rpm = s2 - s0 + q->rpm;
    if (q->rpm < 0)
        q->rpm = 0;
    else if (q->rpm > 15000)
        q->rpm = 15000;

    q->w58 = q->rpm * e->a;
    if (q->type == 1) {
        q->w4C = q->w58 / 256 / 32 / 128;
        q->spd = q->spd * 996 / 1000;
    } else {
        q->w4C = q->w58 / 256 / 32 / 16;
        q->spd = q->spd * 94 / 100;
    }
    if (q->h60)
        q->w4C = q->w4C * 143 / 160;
    if (q->spd < 8)
        q->dir = car->ang;

    if (D_801D9060 != 1) {
        switch (q->type) {
        case 0: car_handle_grip(car); break;
        case 1: car_handle_drift(car); break;
        case 2: car_handle_bumped(car); break;
        case 3: car_handle_spin(car); break;
        }
    }
    if (q->type == 0) {
        if (D_8012CF78 > 0x100000) {
            if (q->spd < D_8012CF78 / 2048) {
                r = (rand() & 0x7F) * 40 / 100;
                D_801D3572 = r;
                D_801D3574 = r * 12 + 0x1800;
            }
        } else {
            D_801D3572 = 0;
            D_801D3574 = 0x1E00;
        }
    }
    if (q->spd < 8)
        q->dir = car->ang;
    if (D_8012CFC0 > 0) {
        D_801D3572 = 0x37;
        D_801D3574 = ((rand() & 3) + 0x38) << 7;
    }
    if (q->h60)
        D_801D3572 = 0;
}
