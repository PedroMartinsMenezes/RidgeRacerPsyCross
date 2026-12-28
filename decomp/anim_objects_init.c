/* 0x80039734: Objects: six animated objects (D_801D7F58, 0x38 bytes each) set from the table D_80074FBC (16 bytes each), D_8012CD28 = 0 */
/* From rr-decomp src/fn/func_80039734.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { s32 used; V4 pos; s32 a; s32 b; u8 pad[0x38 - 0x1C]; } Obj38;
extern Obj38 D_801D7F58[6];
extern V4 D_80074FBC[6];
extern s32 D_8012CD28;
void anim_objects_init(void) {
    Obj38 *o = D_801D7F58;
    V4 *t = D_80074FBC;
    s32 i;
    for (i = 0; i < 6; i++, o++, t++) {
        o->used = 0;
        o->pos = *t;
        o->b = t->w;
        o->a = 0;
    }
    D_8012CD28 = 0;
}
