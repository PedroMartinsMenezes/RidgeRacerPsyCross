/* 0x80024C64: Rivals: places the first five cars at the start, 0x500 apart */
/* From rr-decomp src/fn/func_80024C64.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {            /* the physics state at +0x58 */
    u8  _00[0x30];
    s32 x30;
    u8  _34[0xE];
    s16 x42;
    u8  _44[6];
    s16 x4A;
    u8  _4C[2];
    s16 x4E;
    u8  _50[0x50];
    s32 speed;              /* +0xA0 */
} Phys;
typedef struct { s32 _0[2]; s32 dist; u8 _C[0x4C]; Phys ph; } Rival;
typedef struct { s32 a[5]; } Seg;
extern s16  D_801D77B8;     /* driving direction */
extern s16  D_8007C210;     /* the course */
extern s32  D_801E90E0;     /* track length (in 0x100 units) */
extern Seg *D_801733D8;     /* the course's sections */
extern Seg  D_8005A44C[];
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)

/* the start: the first rivals (k < 5) wait at their grid slot behind the line */
void rival_grid_place(Rival *r, s16 k)
{
    Phys *q = &r->ph;
    s32 cp;
    s16 n;
    s16 m;
    s32 w HOST_INIT(0);
    if (D_801D77B8 == 0) {
        cp = 0x3600;
    } else if (D_801D77B8 == 1) {
        cp = 0x12100;
        if (D_801733D8 == D_8005A44C) {
            cp = 0xB100;
        }
    }
    if (k < 5) {
        if (D_801D77B8 == 0) {
            w = 0x500;
            m = (k < 4) - 1;
            n = k & m;
            cp -= (n * w) & 0xFF00;
            if (cp < 0) {
                if (D_8007C210 < 3) {
                    cp += 0x10000;
                } else {
                    cp += 0x17000;
                }
            }
            if (SEC(r->dist) == cp) {
                q->x4E = 0;
                q->x42 = -1;
                q->x4A = 0;
            }
        } else {
            m = (k < 3) - 1;
            n = k & m;
            if (D_8007C210 < 3) {
                cp += (n << 10) & 0xFC00;
            } else {
                cp = cp + w - w + 0x800; /* w unset here: a global pseudo -> t0 for gcc, folded away by combine */
            }
            if (SEC(r->dist) == cp) {
                q->x4E = 0;
                q->x42 = -1;
                q->x4A = 0;
            }
        }
    } else if (q->speed * 7 / 10 < q->x30) {
        q->x42 = -1;
        q->x4A = 0;
    }
}
