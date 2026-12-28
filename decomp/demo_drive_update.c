/* -O0 */
/* 0x8003D278: Demo: the attract demo with the rival cars driving (screen 5): menu_music_tick; after 1500 frames (50 s) the saved course comes back and screen 2 (the title), music fade at 1380; a button (D_801D35AE & 0x860) leaves to screen 6 with sfx 0x2D and menu_music_demo; rivals_update_demo, camera_update_replay on the followed car in a random camera mode (0, 2 or 3, drawn every 256 frames), demo_camera_pick_car every 64 frames, track_render, world_objects_draw, scenery_render, rivals_draw, sky_draw */
/* From rr-decomp src/fn/func_8003D278.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 b[0x114]; } Car;
extern u16 D_801D77D0, D_8007B1E8, D_80173310, D_801D35AE; extern s16 D_8007C210, D_801733B8, D_8012CDB8, D_801D34F8;
extern s32 D_8012D008, D_801D7E80, D_80173478, D_801D7E70, D_8012CD30, D_801732F8, D_801D7618; extern Car D_801E9250[];
void menu_music_tick(s32); void SetDispMask(s32); void cd_music_set_fade(s32); void sfx_start(s32); void menu_music_demo(void); void rivals_update_demo(void);
void camera_update_replay(s32, Car *); s32 rand(void); s32 demo_camera_pick_car(s32, s32); void track_render(void); void world_objects_draw(void); void scenery_render(void);
void rivals_draw(void); void sky_draw(void);
void demo_drive_update(void) {
    menu_music_tick(1);
    if (!D_801D77D0) {
        D_8007B1E8++;
        D_80173310++;
        if (D_80173310 == 2) SetDispMask(1);
        if (D_80173310 >= 0x5DC) {
            D_8007C210 = D_8012D008;
            D_80173478 = D_801D7E80;
            D_801733B8 = D_801D7E70;
            D_8012CDB8 = 0x80;
            D_801D34F8 = 2;
        }
        if (D_80173310 == 0x564 && D_8012CD30 >= 2) cd_music_set_fade(-1);
        if (D_801D35AE & 0x860) {
            D_8007C210 = D_8012D008;
            D_80173478 = D_801D7E80;
            D_801733B8 = D_801D7E70;
            D_8012CDB8 = 0x80;
            sfx_start(0x2D);
            D_801D34F8 = 6;
            menu_music_demo();
        }
        rivals_update_demo();
    }
    camera_update_replay(D_801D7618, &D_801E9250[D_801732F8]);
    if (!(D_80173310 & 0xFF)) {
        D_801D7618 = rand() & 3;
        if (D_801D7618 == 1) D_801D7618 = 0;
    }
    D_801732F8 = demo_camera_pick_car(0x3F, D_801732F8);
    track_render();
    world_objects_draw();
    scenery_render();
    rivals_draw();
    sky_draw();
}
