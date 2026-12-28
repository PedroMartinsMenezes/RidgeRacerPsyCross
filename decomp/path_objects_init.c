/* 0x80039034: Objects: the 8 moving objects that follow paths (D_801D8128, 0x34 bytes each) cleared, and each path's segment lengths (SquareRoot0 of the point distances, 15 points per path) computed into the table D_80074DBC */
/* From rr-decomp src/fn/func_80039034.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, z, len, inv; } Pt;
typedef struct { s32 a; u8 _4[0x30]; } Slot;
extern Slot D_801D8128[]; extern s32 D_801D7668; extern Pt D_80074DBC[][16];
s32 SquareRoot0(s32);
void path_objects_init(void) {
    s32 i, j;
    Pt *p, *q;
    Slot *sl = D_801D8128;
    for (i = 0; i < 8; i++, sl++) sl->a = 0;
    D_801D7668 = 0;
    for (j = 0; j < 2; j++) {
        p = D_80074DBC[j];
        for (i = 0; i < 15; i++) {
            q = p + 1;
            p->len = SquareRoot0(((p->x - q->x) * (p->x - q->x) + (p->z - q->z) * (p->z - q->z)) << 6);
            p = q;
        }
        p = D_80074DBC[j];
        for (i = 0; i < 15; i++, p++) p->inv = 0x100000 / p->len;
    }
}
