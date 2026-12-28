/* 0x8001DC94: Menu: the course texts (name 0x800730B0[course], second line 0x800730D4[(course - 1) & 3]), an extra line for the extra courses (>= 5) */
/* From rr-decomp src/fn/func_8001DC94.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern char  D_80010244[];  /* "COURSE" */
extern char  D_80010250[];
extern char *D_800730B0[];  /* course names */
extern char *D_800730D4[];
extern char  D_80077178[];  /* "REVERSE" */
void hud_label(s32 x, s32 y, char *text, s32 colour);

void setup_course_text(s32 course) {
    hud_label(0x58, 0xD0, D_80010244, 0x64);
    hud_label(0x80, 0xD0, D_800730B0[course], 0x64);
    hud_label(0x58, 0xDA, D_80010250, 0x64);
    hud_label(0xA8, 0xDA, D_800730D4[(course - 1) & 3], 0x64);
    if (course >= 5) {
        hud_label(0x88, 0xC4, D_80077178, 0x7F);
        hud_label(0x89, 0xC5, D_80077178, 0x11D);
    }
}
