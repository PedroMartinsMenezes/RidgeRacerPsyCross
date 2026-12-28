/* 0x80012670: Disc: (OBJ.RRO data) the model table D_801D35E8 (16 bytes per model: counts of the 6 record types, 40/48/32/64/72/56 bytes) gets each model's record pointer; returns the model count (D_80173318, 319) */
/* From rr-decomp src/fn/func_80012670.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    s16      n[6];          /* quads of each of the 6 record types */
    GPTR(u8) quads;         /* the model's records */
} Model;
extern Model *D_801D35E8;   /* the model table */
extern s32    D_80173318;   /* number of models */

/* OBJ.RRO: a count, the model headers, then each model's records */
s32 obj_models_index(s32 *file) {
    s32 unused;
    s32 n = file[0];
    Model *m = (Model *)(file + 1);
    u8 *a;
    s32 i;
    D_801D35E8 = m;
    a = (u8 *)(m + n);
    for (i = 0; i < n; i++, m++) {
        m->quads = a;
        a += m->n[0] * 40 + m->n[1] * 48 + m->n[2] * 32 + m->n[3] * 64 + m->n[4] * 72 + m->n[5] * 56;
    }
    D_80173318 = n;
    return n;
}
