/* 0x800382A0: Objects (guessed: the helicopter): follows its keyframe script (heli_script_step), engine sound louder near the car; a pass closer than 0x800 plays sfx 0x11 and a fixed impact (car_impact_start 5) */
/* From rr-decomp src/fn/func_800382A0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { u8 p0[8]; s32 dist; s32 pC; VECTOR pos; } Car;
typedef struct {
    GPTR(void) script;      /* D_800747FC: the one landing */
    s32 p4;
    s16 state;              /* the move: 1 fly, 2 wait, -1 next command */
    s16 pA;
    s32 t, T;               /* its frame, its length */
    s32 x, y, z;            /* +0x14 */
    s32 p20;
    s32 fx, fy, fz;         /* +0x24: from */
    s32 p30;
    VECTOR to;              /* +0x34 */
    s32 a44, a48, a4C;      /* angles */
    s32 p50;
    s32 r54, r58, r5C;      /* turn speeds */
    s32 p60;
    s32 a64, a68, a6C;      /* angles turned to */
    s32 p70;
    s32 dist;               /* +0x74: its track position */
} Heli;
extern Car  D_8007C258;     /* the player car */
extern Heli D_801D80A8;
extern s32  D_801D8120;     /* hit the player */
extern s32  D_8012CDE8;     /* the rotor's volume */
extern s32  D_801E90E0;     /* track length (in 0x100 units) */
extern s16  D_801D3578, D_801D357A, D_801D357E, D_801D3580;   /* its sound: volume, pitch, pan */
extern u8   D_800747FC[];
s32  isqrt(s32 n);
void sfx_start(s32 n);
void car_impact_start(s32 kind, Car *car);
void heli_reset(void);
s32  track_pos_diff(s32 a, s32 b);
void heli_script_step(Heli *h);
s32  angle_absdiff2(s32 a, s32 b);

/* the helicopter: its sound by distance, a hit on the player, its script moves (faster when the
 * player is ahead), eased; the angles turned */
void heli_update(void)
{
    VECTOR t;
    VECTOR d;
    s32 m, n, dist, vol, pan, dv, sec, a, sp, div;
    Heli *h = &D_801D80A8;

    div = 4;
    d.vx = D_8007C258.pos.vx - h->x;
    d.vy = D_8007C258.pos.vy - h->y;
    d.vz = D_8007C258.pos.vz - h->z;
    if (d.vx <= 0x1000 && d.vz <= 0x1000 && d.vx >= -0x1000 && d.vz >= -0x1000) {
        dist = isqrt(d.vx * d.vx / 4 + d.vy * d.vy / 4 / 2 + d.vz * d.vz / 4);
        if (D_801D8120 == 0 && dist < 0x800) {
            sfx_start(0x11);
            car_impact_start(5, &D_8007C258);
            D_801D8120 = 1;
        }
        vol = 100 - (dist >> 10);
        if (vol > 100) {
            vol = 100;
        }
        if (vol < 0) {
            vol = 0;
        }
    } else {
        vol = 0;
    }
    pan = vol / 2;
    dv = vol - D_8012CDE8;
    if (dv < -20) {
        dv = -20;
    }
    if (dv > 20) {
        dv = 20;
    }
    sec = ((D_801E90E0 << 16) + D_8007C258.dist) % (D_801E90E0 << 8);
    D_801D3578 = vol;
    D_801D357E = pan;
    D_8012CDE8 = vol;
    D_801D3580 = D_801D357A = (dv / 2 + 60) << 7;
    if ((sec & ~0xFF) == 0x1100 && h->script != D_800747FC) {
        heli_reset();
    }
    a = track_pos_diff(D_8007C258.dist, h->dist);
    if (h->script == D_800747FC) {
        a = 0;
    }
    if (a < 0) {
        sp = 1;
    } else if (a < 0x800) {
        sp = 2;
    } else if (a < 0x1000) {
        sp = 4;
    } else {
        sp = 16;
    }
    if (h->state == -1) {
        do
            heli_script_step(h);
        while (h->state == -1);
    }
    switch (h->state) {
    case 1:
        h->t += sp;
        if (h->t >= h->T) {
            h->state = -1;
            h->t = h->T;
        }
        n = h->T - h->t;
        m = h->t;
        t.vx = (n * h->fx + m * h->to.vx) / h->T;
        t.vy = (n * h->fy + m * h->to.vy) / h->T;
        t.vz = (n * h->fz + m * h->to.vz) / h->T;
        if (h->t < 32) {
            div = 12 - h->t / 4;
        } else if (h->T - 32 < h->t) {
            div = 12 - (h->T - h->t) / 4;
        } else {
            div = 4;
        }
        break;
    case 2:
        h->t += sp;
        if (h->t >= h->T) {
            h->state = -1;
        }
        div = 12;
        t = h->to;
        break;
    }
    h->x += (t.vx - h->x) / div;
    h->y += (t.vy - h->y) / div;
    h->z += (t.vz - h->z) / div;
    if (h->a64 != h->a44) {
        h->a44 = (sp * h->r54 + h->a44) & 0xFFF;
        if (angle_absdiff2(h->a64, h->a44) < sp * 16) {
            h->a44 = h->a64;
        }
    }
    if (h->a68 != h->a48) {
        h->a48 = (sp * h->r58 + h->a48) & 0xFFF;
        if (angle_absdiff2(h->a68, h->a48) < sp * 16) {
            h->a48 = h->a68;
        }
    }
    if (h->a6C != h->a4C) {
        h->a4C = (sp * h->r5C + h->a4C) & 0xFFF;
        if (angle_absdiff2(h->a6C, h->a4C) < sp * 16) {
            h->a4C = h->a6C;
        }
    }
}
