/* 0x800204C8: HUD (unused, no caller): (lap, laps) the text n/m at (240, 8) from the string at 0x80077198 (digits patched at +4 / +6), lap clamped to laps */
/* From rr-decomp src/fn/func_800204C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern char D_80077198[];   /* "LAP x/y" style text, digits at +4 and +6 */
void hud_label(s32 x, s32 y, char *s, s32 c);
void unused_hud_draw_lap_count(s32 lap, s32 laps) {
    if (lap > 0) {
        if (laps < lap) lap = laps;
        D_80077198[4] = lap + '0';
        D_80077198[6] = laps + '0';
        hud_label(0xF0, 8, D_80077198, 0x64);
    }
}
