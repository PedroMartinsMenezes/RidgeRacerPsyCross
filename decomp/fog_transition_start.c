/* 0x80025EB0: Render: starts a fog colour transition (target colour, length, optional depth) from a fog script step */
/* From rr-decomp src/fn/func_80025EB0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 b[4]; } B4;
typedef struct { u8 _0[4]; B4 loc; u16 h8; u16 _a; u16 hC; u16 hE; } Req;
typedef struct { s16 h0; B4 l2; B4 l6; B4 lA; s16 hE, h10, h12, h14, h16, h18; } St;
extern St D_80173150;
void fog_transition_start(Req *p) {
    D_80173150.h0 = 1;
    D_80173150.lA = p->loc;
    D_80173150.l6 = D_80173150.l2;
    D_80173150.hE = 0;
    D_80173150.h10 = p->h8;
    D_80173150.h12 = p->hC;
    if ((D_80173150.h14 = (p->hE >> 15) ^ 1)) {
        D_80173150.h16 = D_80173150.l2.b[3];
        D_80173150.h18 = p->hE;
    }
}
