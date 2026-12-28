/* 0x8002252C: Rivals: follows / overtakes its target car (+0x96; 0xC = the player), lane by rival_lane_pick */
/* From rr-decomp src/fn/func_8002252C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u8 p0[0x30]; s32 x30; u8 p34[8]; s16 h3C; u8 p3E[2]; s16 h40, h42; u8 p44[6]; s16 h4A;
    u8 p4C[2]; s16 h4E; u8 p50[8]; s32 x58; u8 p5C[0x24]; s32 x80;
} Phys;
typedef struct {
    u8 p0[8]; s32 x8, xC; u8 p10[0x48]; Phys ph; u8 pDC[0xC];
} CarH;
typedef struct {
    u8 p0[8]; s32 x8, xC; u8 p10[0x78]; s32 x88; u8 p8C[8]; s16 h94; u16 h96; s16 h98, h9A;
    u8 p9C[6]; s16 hA2; u8 pA4[2]; s16 hA6; u8 pA8[8]; s32 xB0; u8 pB4[0x24]; s32 xD8; u8 pDC[4];
    s32 xE0; u8 pE4[0x30];
} Car;
extern Car D_801E9250[];
extern s32 D_8007C2F8, D_8007C264, D_801E90E0;
extern s16 D_8007C210;
void rival_lane_pick(Car *, s32, s32);
s32 abs_diff(s32, s32);
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void rival_lane_update(Car *c, s32 a)
{
    u16 idx = c->h96;
    s32 st = c->h9A;
    Phys *q = &((CarH *)c)->ph;
    s32 d, lim, sp;
    s32 t, v;
    s32 buf[4];
    if (st == -1) {
        if ((s16)idx == st)
            goto none;
        if ((s16)idx == 12) {
            d = c->xE0;
            lim = D_8007C2F8;
        } else {
            d = c->xD8;
            lim = D_801E9250[(s16)idx].x88;
        }
        if (lim < q->x30) {
            if (d >= 400)
                goto call1;
            q->h42 = idx;
            q->h4E = q->h3C;
            if (q->h3C == 0)
                q->h4E = 1;
            if ((s16)idx == 12)
                goto call1;
            if (D_801E9250[(s16)idx].h9A == -1) {
                D_801E9250[(s16)idx].h9A = -2;
                goto call1;
            }
            q->h42 = -1;
            q->h4A = 4;
            goto call1;
        }
        if (q->x80 < 250) {
            t = c->xC;
            q->h4E = 1;
            q->x58 = t;
            return;
        }
        goto call0;
    none:
        if (c->h98 < 0)
            goto call0;
        c->xB0 = c->xC;
        t = c->h94;
        if (!t)
            v = 1;
        else
            v = t;
        c->hA6 = v;
        return;
        /* dead empty loop: its LOOP_END note stops cse from following the
           st != -1 jump into the st == -2 block (keeps -1 / q out of a1) */
        do { } while (0);
    }
    if (st == -2) {
        c->xB0 = c->xC;
        {
            s16 w;
            t = c->h94;
            if (!t)
                w = 1;
            else
                w = t;
            c->hA6 = w;
        }
        if (q->h40 == -1 || D_801E9250[q->h40].h9A != a) {
            q->h42 = -1;
            q->h4A = 0;
        }
        return;
    }
    if (st == -3) {
        if (c->hA2 >= 0)
            return;
    call0:
        rival_lane_pick(c, a, 0);
        return;
    }
    if ((s16)idx == 12) {
        d = c->xE0;
        lim = D_8007C2F8;
        sp = D_8007C264;
    } else {
        d = c->xD8;
        lim = D_801E9250[(s16)idx].x88;
        sp = D_801E9250[(s16)idx].xC;
    }
    if (d > 400 || q->x30 < lim) {
        q->h42 = -1;
        q->h4A = 0;
        goto call1;
    }
    if (d < 250 && abs_diff(c->xC, sp) < 45) {
        q->h42 = -1;
        q->h4A = 4;
        { rival_lane_pick(c, a, 1); return; }
    }
    if (q->h40 != -1) {
        if ((s16)idx == 12)
            { rival_lane_pick(c, a, 1); return; }
        if (q->x30 < D_801E9250[(s16)idx].x88)
            q->h4A = 3;
        { rival_lane_pick(c, a, 1); return; }
    }
    if (D_8007C210 < 3) {
        if ((u32)(SEC(c->x8) - 0x9500) > 0x700) { rival_lane_pick(c, a, 1); return; }
    } else if ((u32)(SEC(c->x8) - 0x8200) > 0xC00)
        goto call1;
    q->h42 = -1;
    q->h4A = 3;
call1:
    rival_lane_pick(c, a, 1);
}
