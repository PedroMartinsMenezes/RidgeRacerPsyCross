/* 0x80039DB0: CD-DA: (l->l, l->r, r->r, r->l) CdMix with those levels (D_801D75F0) */
/* From rr-decomp src/fn/func_80039DB0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 val0, val1, val2, val3; } CdlATV;
extern CdlATV D_801D75F0;
void CdMix(CdlATV *);
void cd_mix_set(s32 ll, s32 lr, s32 rl, s32 rr) {
    D_801D75F0.val0 = ll; D_801D75F0.val1 = lr; D_801D75F0.val2 = rl; D_801D75F0.val3 = rr;
    CdMix(&D_801D75F0);
}
