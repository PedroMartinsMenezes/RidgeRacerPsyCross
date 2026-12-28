/* 0x8002B4A8: Replay (guessed: the demo replay screen, reached through the screen table, no jal caller): frame counter D_80173310 (display on at frame 2), music fade 120 frames before the end D_801D77F0, at the end screen 2, a button (D_801D35AE & 0x860) leaves to screen 6 with sfx 0x2D and menu_music_demo; per frame replay_frame_load into the player car and D_801E9250, camera_update_replay (mode 1 for frames 1..74), track_render, world_objects_draw, scenery_render, sky_draw, replay_label_draw. D_801D77D0 set: frozen */
/* From rr-decomp src/fn/func_8002B4A8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 b[0x114]; } Car;
extern u16 D_801D77D0, D_80173310, D_8007B1E8, D_801D35AE; extern s16 D_8012CDB8, D_801D34F8, D_8007C210;
extern s32 D_801D77F0, D_8012D008, D_8012CD30; extern u8 D_8007C258[]; extern Car D_801E9250[];
void menu_music_tick(s32); void SetDispMask(s32); void cd_music_set_fade(s32); void sfx_start(s32); void menu_music_demo(void);
void replay_frame_load(s32, void *, Car *); void camera_update_replay(s32, void *); void track_render(void); void world_objects_draw(void);
void scenery_render(void); void replay_rival_draw(void); void sky_draw(void); void replay_label_draw(void);
void replay_demo_update(void) {
    menu_music_tick(1);
    if (!D_801D77D0) {
        D_80173310++;
        D_8007B1E8++;
        if (D_80173310 - 1 == 2) SetDispMask(1);
        if (D_80173310 >= D_801D77F0) {
            D_8012CDB8 = 0x80;
            D_801D34F8 = 2;
            D_8007C210 = D_8012D008;
        }
        if (D_80173310 == D_801D77F0 - 120 && D_8012CD30 >= 2) cd_music_set_fade(-1);
        if (D_801D35AE & 0x860) {
            D_8012CDB8 = 0x80;
            sfx_start(0x2D);
            D_801D34F8 = 6;
            menu_music_demo();
            D_8007C210 = D_8012D008;
        }
        replay_frame_load(D_80173310, D_8007C258, D_801E9250);
    }
    { s32 f; if (D_80173310 == 0 || (f = 1, D_80173310 >= 75)) f = 0; camera_update_replay(f, D_8007C258); }
    track_render();
    world_objects_draw();
    scenery_render();
    replay_rival_draw();
    sky_draw();
    replay_label_draw();
}
