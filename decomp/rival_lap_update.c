/* 0x80023C58: Rivals: lane bounds check and lap counting for the car */
/* From rr-decomp src/fn/func_80023C58.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {            /* the physics state at +0x58 */
    u8  p0[8]; s32 lane; u8 p1[0x36]; s16 h42; u8 p2[6]; s16 h4A; u8 p3[2]; s16 h4E;
    u8  p4[4]; s16 h54, h56; s32 target;
} Phys;
typedef struct { u8 p0[0x58]; Phys ph; } Rival;
extern s16 D_801D77B8;      /* driving direction */
extern s32 D_8012CD80;      /* the road's edges */
extern s32 D_8007C510;
#define SIGN(d) \
    if (d == 0) q->lane = 0; \
    else if (d > 0) q->lane = 1; \
    else if (d < 0) q->lane = -1;

/* the rival's steering towards its lane (x: its offset across the track); back from the edges */
void rival_lap_update(u8 *c, s32 x)
{
    s16 dir = 0;
    Phys *q = (Phys *)(c + 0x58);
    s32 d;
    if (*(s16 *)(c + 0x94) == 0 || *(s16 *)(c + 0x94) != *(s16 *)(c + 0xA6)) {
        *(s16 *)(c + 0xA6) = 0;
    }
    if (D_801D77B8 == 0) {
        if (D_8012CD80 < x) {
            dir = 1;
        } else if (x < D_8007C510) {
            dir = -1;
        }
    } else if (D_801D77B8 == 1) {
        if (x < D_8012CD80) {
            dir = 1;
        } else if (D_8007C510 < x) {
            dir = -1;
        }
    }
    if (dir == 1) {
        q->h4E = dir;
        q->lane = D_8012CD80 - x - 1;
        q->target = D_8012CD80 * 9 / 10;
        if (q->h4A != -2) {
            q->h4A = 4;
        }
    } else if (dir == -1) {
        q->h4E = dir;
        q->lane = D_8007C510 - x + 1;
        q->target = D_8007C510 * 9 / 10;
        if (q->h4A != -2) {
            q->h4A = 4;
        }
    }
    if (q->h42 != -1 && q->h4E == 0) {
        q->h4E = 1;
    }
    if (q->h42 >= -1) {
        if (q->h54 == 1) {
            if (D_801D77B8 == 1) {
                if (x > 60) {
                    q->lane = -5;
                } else if (x < -60) {
                    q->lane = 5;
                }
            } else if (D_801D77B8 == 0) {
                if (x > 70) {
                    q->lane = -4;
                } else if (x < -70) {
                    q->lane = 4;
                }
            }
        }
        if (dir == 0) {
            d = q->target - x;
            if (d >= 5) {
                if (q->lane < 3) q->lane++;
            } else if (d <= -5) {
                if (q->lane >= -2) q->lane--;
            } else if (d >= 4) {
                if (q->lane < 2) q->lane++;
                else if (q->lane >= 4) q->lane--;
            } else if (d <= -4) {
                if (q->lane >= -1) q->lane--;
                else if (q->lane < -3) q->lane++;
            } else {
                SIGN(d)
            }
        }
    } else if (q->h42 == -2) {
        d = q->target - x;
        SIGN(d)
    } else if (q->h42 == -3) {
        q->lane = 0;
        if (q->h4A == -2 && q->h56 == 2) {
            d = D_8007C510 - x;
            SIGN(d)
        }
    }
}
