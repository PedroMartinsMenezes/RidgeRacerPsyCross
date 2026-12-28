/* -O0 */
/* 0x8003CBD8: Menu (guessed: the music select screen, reached through the screen table): CD music track D_801D7610 (0..5 = CD tracks 2..7) played after a 60-frame delay; left / right move the cursor D_801D77A0 over three buttons (previous, OK, next), a button on previous / next changes the track, on OK starts the race (screen 0x11, fades the music); per frame rivals_update_demo, camera_update_replay on the followed car D_801732F8 (demo_camera_pick_car picks it), track_render, world_objects_draw, scenery_render, rivals_draw, sky_draw, music_select_draw */
/* From rr-decomp src/fn/func_8003CBD8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 b[0x114]; } Car;
extern u16 D_801D77D0, D_8007B1E8, D_80173310, D_801D35AE; extern s16 D_8007C210, D_801733B8, D_8012CDB8, D_801D34F8;
extern s32 D_8012D0B8, D_8012D8F0, D_801D7610, D_801D77A0, D_8012D008, D_801D7E80, D_80173478, D_801D7E70, D_801732F8, D_801D7618;
extern Car D_801E9250[];
void cd_music_seek(s32); void cd_music_play(void); void cd_music_set_fade(s32); s32 cd_music_status(void); void SetDispMask(s32);
void menu_music_reset(void); void menu_music_delay_start(void); void menu_music_demo(void); void rivals_update_demo(void); void camera_update_replay(s32, Car *);
s32 demo_camera_pick_car(s32, s32); void track_render(void); void world_objects_draw(void); void scenery_render(void); void rivals_draw(void);
void sky_draw(void); void music_select_draw(void);
void music_select_update(void) {
    s32 r;
    if (D_8012D0B8 > 0) {
        if (--D_8012D0B8 == 0) {
            if (D_8012D8F0) {
                cd_music_seek(D_8012D8F0);
                D_8012D0B8 = 0x3C;
                D_8012D8F0 = 0;
            } else {
                cd_music_play();
                cd_music_set_fade(0x80);
            }
        }
    } else {
        r = cd_music_status();
        if (r == 0) {
            D_801D7610++;
            D_801D7610 = (D_801D7610 + 6) % 6;
            cd_music_seek(D_801D7610 + 2);
            D_8012D0B8 = 0x3C;
        }
    }
    if (!D_801D77D0) {
        D_8007B1E8++;
        D_80173310++;
        if (D_80173310 == 2) SetDispMask(1);
        if ((D_801D35AE & 0x8000) && D_801D77A0 > 0) D_801D77A0--;
        if ((D_801D35AE & 0x2000) && D_801D77A0 < 2) D_801D77A0++;
        if (D_801D35AE & 0x860) {
            switch (D_801D77A0) {
            case 0:
                D_801D7610--;
                D_801D7610 = (D_801D7610 + 6) % 6;
                if (D_8012D0B8 == 0) {
                    cd_music_seek(D_801D7610 + 2);
                    D_8012D0B8 = 0x3C;
                } else {
                    D_8012D8F0 = D_801D7610 + 2;
                }
                break;
            case 2:
                D_801D7610++;
                D_801D7610 = (D_801D7610 + 6) % 6;
                if (D_8012D0B8 == 0) {
                    cd_music_seek(D_801D7610 + 2);
                    D_8012D0B8 = 0x3C;
                } else {
                    D_8012D8F0 = D_801D7610 + 2;
                }
                break;
            case 1:
                D_8012CDB8 = 0x80;
                D_8007C210 = D_8012D008;
                D_80173478 = D_801D7E80;
                D_801733B8 = D_801D7E70;
                D_801D34F8 = 0x11;
                menu_music_reset();
                menu_music_delay_start();
                menu_music_demo();
                cd_music_set_fade(-2);
                break;
            }
        }
        rivals_update_demo();
    }
    camera_update_replay(D_801D7618, &D_801E9250[D_801732F8]);
    D_801732F8 = demo_camera_pick_car(0xFF, D_801732F8);
    track_render();
    world_objects_draw();
    scenery_render();
    rivals_draw();
    sky_draw();
    music_select_draw();
}
