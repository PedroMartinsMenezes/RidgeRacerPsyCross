/* 0x80039CD0: Objects (unused): counts the active ones of the six animated objects (D_801D7F58, 0x38 bytes each) */
/* From rr-decomp src/fn/func_80039CD0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s32 active; u8 _4[0x38 - 4]; } AnimObj;
extern AnimObj D_801D7F58[6];

s32 unused_anim_objects_count_active(void) {
    AnimObj *o;
    s32 a;
    s32 n;
    s32 i;

    o = D_801D7F58;
    n = 0;
    i = 5;
    do {
        a = o->active;
        i -= 1;
        o++;
        n += a != 0;
    } while (i >= 0);
    return n;
}
