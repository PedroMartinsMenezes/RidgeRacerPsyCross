/* 0x80038B80: Objects (guessed): D_801D3588 = rand() & 0x3FF, a random phase set after heli_reset in race_init */
/* From rr-decomp src/fn/func_80038B80.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
s32 rand(void);
extern s32 D_801D3588;
void heli_phase_init(void) { { s32 *p = &D_801D3588; *p = rand() & 0x3FF; } }
