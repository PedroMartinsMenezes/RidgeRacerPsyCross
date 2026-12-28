/* 0x80023B2C: Rivals: steering toward the track heading ahead (rival_heading_blend), with a fixed section on one route */
/* From rr-decomp src/fn/func_80023B2C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[0x4E];
    s16 blending;           /* +0x4E (+0xA6 of the car) */
    u8  _50[0x6C - 0x50];
    s32 heading;            /* +0x6C (+0xC4) */
} Steer;
typedef struct {
    u8    _00[8];
    s32   dist;             /* +0x08: distance along the track */
    u8    _0C[0x58 - 0x0C];
    Steer s;                /* +0x58 */
} Rival;

extern s16 D_801D77B8;      /* driving direction */
extern s32 D_801E90E0;      /* track length (in 0x100 units) */
void rival_heading_blend(Steer *s, s32 t);
s32  angle_lerp(s32 a, s32 b, s32 t);

void rival_steer(Rival *r) {
    Steer *s = &r->s;
    s32 a = *(s32 *)((u8 *)r + 0xC8);
    s32 b = *(s32 *)((u8 *)r + 0xD4);
    s32 f = r->dist & 0xFF;
    s16 done = 0;
    if (D_801D77B8 == 1
        && (u32)((((r->dist + (D_801E90E0 << 16)) % (D_801E90E0 << 8)) & ~0xFF) - 0x6801) < 0x7FF) {
        rival_heading_blend(s, f);
        done = 1;
    }
    if (done != 1) {
        if (s->blending == 0) {
            if (D_801D77B8 == 0) {
                s->heading = 0x800 - angle_lerp(a, b, f);
            } else if (D_801D77B8 == 1) {
                s->heading = 0x800 - angle_lerp(b, a, f);
            }
        } else {
            rival_heading_blend(s, f);
        }
    }
}
