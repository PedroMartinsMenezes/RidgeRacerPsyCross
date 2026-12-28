/* 0x8003A198: CD-DA music: returns the play state D_80173440 that cd_music_play_tick keeps: 1 play requested, 2 playing, 0 the track ended (CdReady DataEnd), 0x80 | n a CD error; music_select_update moves to the next track at 0 */
/* From rr-decomp src/fn/func_8003A198.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u8 D_80173440;
u8 cd_music_status(void) { u8 pad[24]; return D_80173440; }
