/* 0x8002B6F4: Replay (guessed: the replay after a race, reached through the screen table): like replay_demo_update (replay_frame_load, camera_update_replay, track_render, world_objects_draw, scenery_render, replay_rival_draw, sky_draw) with hud_draw_race_results over it; music fade 120 / 30 frames before the end D_801D77F0; at the end (or a button unless D_8012CF50) screen 0x0D, or 0x25 when D_8012CF50 is set; with D_8012CF50 a closing effect (screen_fade_draw) in the last 90 frames */
/* From rr-decomp src/fn/func_8002B6F4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
extern u16 D_801D77D0, D_80173310, D_8007B1E8;
extern s32 D_801D77F0, D_8012CF50, D_80173468, D_801E9218;
extern u16 D_801D35A8[];
extern s16 D_801D34F8, D_8012CDB8;
extern u8 D_8007C258[], D_801E9250[];
void SetDispMask(s32);
void cd_music_set_fade(s32);
void cd_music_seek(s32);
void replay_frame_load(s32, void *, void *);
void camera_update_replay(s32, void *);
void track_render(void);
void world_objects_draw(void);
void scenery_render(void);
void replay_rival_draw(void);
void sky_draw(void);
void hud_draw_race_results(s32);
void screen_fade_draw(s32, s32);
void replay_results_update(void)
{
    s32 n, f;
    if (D_801D77D0 == 0) {
        D_80173310++;
        D_8007B1E8++;
        if (D_80173310 - 1 == 2)
            SetDispMask(1);
        if (D_80173310 == D_801D77F0 - 120 && D_8012CF50 == 0)
            cd_music_set_fade(-1);
        if (D_80173310 == D_801D77F0 - 30 && D_8012CF50 == 0) {
            cd_music_seek(12);
            D_80173468 = 1;
        }
        if (D_80173310 >= D_801D77F0 || (D_8012CF50 == 0 && (D_801D35A8[3] & 0x860))) {
            if (D_8012CF50) {
                D_801D34F8 = 0x25;
                D_801D77F0 = D_801E9218;
            } else {
                D_8012CDB8 = 0x80;
                D_801D34F8 = 13;
            }
            if (D_80173468 == 0)
                cd_music_seek(12);
        }
    }
    replay_frame_load(D_80173310, D_8007C258, D_801E9250);
    if (D_80173310 == 0 || (f = 1, D_80173310 >= 75))
        f = 0;
    camera_update_replay(f, D_8007C258);
    track_render();
    world_objects_draw();
    scenery_render();
    replay_rival_draw();
    sky_draw();
    hud_draw_race_results(D_80173310);
    if (D_8012CF50 && D_801D77F0 - 90 < D_80173310) {
        n = (D_80173310 - (D_801D77F0 - 90)) * 3;
        if (n > 320)
            n = 320;
        screen_fade_draw(n, 2);
    }
}
