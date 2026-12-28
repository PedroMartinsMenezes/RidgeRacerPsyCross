/* 0x800355A4: Objects (guessed): scratchpad parameters for drawing the OBJ.RRO models (table 0x801D35F0 / 0x801D35E8, mirror flag D_8012D088) */
/* From rr-decomp src/fn/func_800355A4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[4]; } Colour;
extern s32 D_801D35E8;      /* the model table */
extern s32 D_801D35F0[];    /* the track cell table */
extern s32 D_8012D088;      /* mirrored */

/* the object renderers' work area in the scratchpad (0x1F800038..) */
#define SCRATCH(T, off)  GADDR(T, 0x1F800000 + (off))

void obj_draw_setup(s32 detail) {
    Colour *s, *d;
    *SCRATCH(GPTR(s32) *, 0x3C) = D_801D35F0;
    *SCRATCH(s32 *, 0x40) = D_801D35E8;
    s = SCRATCH(Colour *, 0x20); d = SCRATCH(Colour *, 0x44); *d = *s;
    s = SCRATCH(Colour *, 0x24); d = SCRATCH(Colour *, 0x48); *d = *s;
    *SCRATCH(s32 *, 0x54) = 0x1000;
    *SCRATCH(s32 *, 0x58) = detail;
    *SCRATCH(s32 *, 0x5C) = D_8012D088;
}
