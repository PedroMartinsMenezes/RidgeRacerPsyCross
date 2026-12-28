/* 0x80033FBC: Render: AddNoDiv with the rotation flipped in X when the work area's mirror flag (+0x24) is set */
/* From rr-decomp src/fn/func_80033FBC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[0x24];
    s32 mirrored;           /* +0x24: the course is mirrored (x flipped) */
} Work;

void FlipRotMatrixX(void);
s32  AddNoDiv(s32 p, Work *w, s32 a2, s32 a3);

s32 addnodiv_mirrored(s32 p, Work *w, s32 a2, s32 a3) {
    s32 unused[8];
    if (w->mirrored) {
        FlipRotMatrixX();
        p = AddNoDiv(p, w, a2, a3);
        FlipRotMatrixX();
    } else {
        p = AddNoDiv(p, w, a2, a3);
    }
    return p;
}
