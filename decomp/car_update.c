/* 0x8001C490: Car physics, one frame (car struct, e.g. the player at 0x8007C258; 6 call sites): gears (manual from the pad when +0x80, else automatic by rpm +0x84), car_steer_input, car_drive_update, heading and position, track_locate, car_wall_collide / car_cars_collide (speed loss, car_push_start), jumps (+0x60 airborne, landing sfx 0x1B / 0x1D), the course flip at fixed track positions, then car_push_update / car_impact_update / car_jump_update / car_pitch_squat / car_suspension_update */
/* From rr-decomp src/fn/func_8001C490.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct {
    u8 _0[8]; s32 w8; u8 _c[4]; s32 w10; u8 _14[8]; s32 w1C; u8 _20[0xA]; s16 gear;
    u8 _2c[0x1C]; s32 spd; u8 _4c[4]; s32 w50; s32 w54; s32 w58; s32 type;
    s16 h60; s16 h62; s32 w64; u8 _68[0x10]; s32 w78;
} Phys;
typedef struct {
    u8 _0[8]; s32 w8; s32 wC; VECTOR pos; VECTOR f20; u8 _30[8]; s32 w38; u8 _3c[4]; s32 w40;
    u8 _44[0x14];
    union {
        Phys ph;
        struct { u8 _0[0x28]; s16 h80; s16 gear; s32 rpm; u8 _88[0x2C]; s32 wB4; } c;
    } u;
} Car;
extern u8 D_801D35A9;
extern u16 D_801D35AE;
extern s16 D_801D9060, D_801733B8, D_8007C210;
extern s16 D_801D7780[][8];
extern s32 D_80077140, D_8012CFA8, D_8012CFC0, D_801E90E0, D_8012D088, D_8007C4D8, D_801D7EC0, D_801732F0;
void car_steer_input(Car *); void car_drive_update(Car *);
void track_locate(VECTOR *, VECTOR *, s32, s32 *, s32 *);
s32 car_wall_collide(s32, s32, s32, s32);
void car_impact_start(s32, Car *); void sfx_start(s32); void skid_mark_place(Car *);
void obj_draw_setup(s32, s32, s32);
s32 car_cars_collide(Car *);
void car_push_update(Car *); void car_impact_update(Car *); void car_jump_update(Car *); void car_pitch_squat(Car *); void car_suspension_update(Car *);
void track_pose_at(s32, s32, VECTOR *, VECTOR *);
s32 track_heading_at(s32);
s32 rsin(s32); s32 rcos(s32);
void car_push_start(Car *, s32, s32);
void car_update(Car *car) {
    Phys *q = &car->u.ph;
    VECTOR unk;
    VECTOR pos;
    VECTOR tmp;
    s32 seg;
    s32 w4c;
    s32 a, g, r, t, y, hit, warp, gg, rr, sp, v, u;
    s32 h, c, ga, gb;
    warp = 0;
    a = D_801D35A9 == 0x23;
    if (D_801D9060 >= 2) {
        if (car->u.c.h80) {
            if (D_801D35AE & D_801D7780[a][1]) {
                if (car->u.c.gear < 6) car->u.c.gear++;
            }
            if (D_801D35AE & D_801D7780[a][0]) {
                if (q->gear >= 2) q->gear--;
            }
        } else if (D_801D9060 != 1 && car->u.c.wB4 != 3) {
            if (car->u.c.rpm < 0xDAC - (6 - car->u.c.gear) * 200) {
                if (car->u.c.gear >= 2) car->u.c.gear--;
            } else if (car->u.c.rpm > 0x1900) {
                if (car->u.c.gear < 6) car->u.c.gear++;
            }
        }
    }
    car_steer_input(car);
    if (D_801D9060 < 5) {
        sp = q->spd;
        if (sp < 0x100 && q->type == 0) {
            v = q->w1C * D_80077140 / 256 * sp / 256;
        } else if (sp < 0x200 && q->type == 3) {
            v = q->w1C * D_80077140 / 256 * sp / 512;
        } else {
            v = q->w1C * D_80077140 / 256;
        }
        q->w54 += v / 256;
    }
    car_drive_update(car);
    if (D_801D9060 == 1) q->spd = 0;
    u = q->spd * 3;
    if (u > 0x1000) u = 0x249;
    car->w38 = (u + car->w38) & 0xFFF;
    if (q->spd > 800) car->w38 = car->w38 | 0x1000;
    pos.vx = q->w8 / 256 + car->pos.vx;
    pos.vz = q->w10 / 256 + car->pos.vz;
    tmp = car->f20;
    track_locate(&pos, &tmp, q->w78, &seg, &w4c);
    hit = car_wall_collide(pos.vx, pos.vz, 0x800 - car->f20.vy, seg);
    if (hit) car_impact_start(2, car);
    /* do-while(0): loop_depth double les refs de y -> priorite global-alloc > hit (y en s0, hit en s3) */
    do { y = pos.vy - 8; } while (0);
    if (q->h60) {
        q->h62++;
        pos.vy = q->w64 / 8 + car->pos.vy;
        q->w64 += 12;
        if (q->w64 > 0 && y < pos.vy) {
            D_8012CFA8 = 0;
            q->h60 = 0;
            car_impact_start(1, car);
            sfx_start(q->h62 >= 16 ? 0x1D : 0x1B);
            D_8012CFC0 = q->h62 / 3;
            if (q->h62 >= 21) skid_mark_place(car);
        }
    }
    if (D_801D9060 == 2) {
        if (D_801733B8 == 0) {
            if (((((D_801E90E0 << 16) + seg) % (D_801E90E0 << 8)) & ~0xFF) == 0x4500) goto spin;
        } else {
            if (((c = D_8007C210 < 3) && ((((D_801E90E0 << 16) + seg) % (D_801E90E0 << 8)) & ~0xFF) == 0x9D00)
                || (!c && ((((D_801E90E0 << 16) + seg) % (D_801E90E0 << 8)) & ~0xFF) == 0x10D00)) {
            spin:
                if (q->spd > 730) {
                    car->f20.vy += 0x800;
                    D_8012D088 = D_8012D088 == 0;
                    ga = q->w50 += 0x800;
                    gb = q->w54 += 0x800;
                    D_8007C4D8 += 0x800;
                    obj_draw_setup(5, ga, gb);
                } else {
                    hit |= 1;
                    warp = 1;
                }
            }
        }
    }
    h = 0;
    if (D_801D9060 >= 2) h = car_cars_collide(car);
    if (q->h60 == 0) pos.vy = y;
    car->w40 = y;
    if (hit == 0 && h == 0) {
        car->pos = pos;
        car->pos.vy += D_801D7EC0;
        car->f20.vx = tmp.vx;
        car->w8 = ((D_801E90E0 << 16) + seg) % (D_801E90E0 << 8);
        car->wC = w4c;
        car_push_update(car);
        car_impact_update(car);
        car_jump_update(car);
        car_pitch_squat(car);
        car_suspension_update(car);
        return;
    }
    D_801732F0 -= 5000;
    track_pose_at(car->w8, 0, &pos, &tmp);
    if (warp) {
        r = track_heading_at(car->w8);
        if (D_801733B8) {
            car_push_start(car, -rsin(r) / 16, -rcos(r) / 16);
        } else {
            car_push_start(car, rsin(r) / 16, rcos(r) / 16);
        }
    } else {
        car_push_start(car, pos.vx - car->pos.vx, pos.vz - car->pos.vz);
    }
    q->w58 = q->w58 * 80 / 100;
    q->spd = q->spd * 70 / 100;
}
