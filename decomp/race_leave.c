/* 0x80014AE4: Race: (screen) leaves the race for another screen (game_race_loop: 0 restart = race_init, 6 the race setup menu, 0x1D the results replay, 0x0F): sfx_keyoff_all, reverb off (sfx_reverb_set(0, 0, 0), sfx_reverb_enable(0)); except towards 0x1D / 0x0F the music fades out (cd_music_set_fade(-0x80)) and cd_music_request_stop; the two sound flags D_801D3542 / D_801D3548 cleared, then D_801D34F8 = screen */
/* From rr-decomp src/fn/func_80014AE4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s16 D_801D3548, D_801D3542, D_801D34F8;
void sfx_keyoff_all(void); void sfx_reverb_set(s32, s32, s32); void sfx_reverb_enable(s16); void cd_music_set_fade(s32); void cd_music_request_stop(void);
/* change game state (stops sound / CD audio except for states 0x1D and 0xF) */
void race_leave(s32 state) {
    sfx_keyoff_all();
    sfx_reverb_set(0, 0, 0);
    sfx_reverb_enable(0);
    if (state != 0x1D && state != 0xF) {
        cd_music_set_fade(-0x80);
        cd_music_request_stop();
    }
    D_801D3548 = 0;
    D_801D3542 = 0;
    D_801D34F8 = state;
}
