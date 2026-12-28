/* 0x800132D4: HUD: (buffer) hud_static_prims_build on that drawing buffer's HUD primitives (DB + 0x22B70: hud_mode, hud_sprt[0..4]) */
/* From rr-decomp src/fn/func_800132D4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 pad[0x22B70]; u8 x[0x22BF4 - 0x22B70]; } Buf;
extern Buf D_8012D950[];
void hud_static_prims_build(void *);
void hud_static_prims_init(s32 i) {
    Buf *p = &D_8012D950[i];
    hud_static_prims_build(p->x);
}
