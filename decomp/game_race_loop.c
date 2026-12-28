/* 0x80014C2C: Race: screen 1, the race frame: the cars, the camera, the track and objects, the HUD, the start / finish / replay states (D_801D9060) */
/* From rr-decomp src/fn/func_80014C2C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
/* jtbl: jtbl_800100D8 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef short s16;
#include "guest.h"
typedef struct {
    s16 flag; s16 p0[3]; s32 pos;
    u8 p1[0x58 - 0xC]; s32 w58;
    u8 p2[0xA0 - 0x5C]; s32 spd;
    u8 p3[0xB4 - 0xA4]; s32 type;
    u8 p4[0xCC - 0xB8]; s16 hCC;
    u8 p5[0xD4 - 0xCE]; s16 lap;
    u8 p6[0xDC - 0xD6]; s32 t[5]; s32 u[5];
    u8 p7[0x114 - 0x104];
} Car;
extern Car D_8007C258, D_801E9250[];
extern Car *D_8007C248;
extern u16 D_80173310, D_801D35AE, D_801D77D0, D_8007B1E8;
extern s16 D_8007C210, D_801D9060, D_801D77C0, D_8012CF58, D_801733B8, D_8012CDB8, D_801E91A0, D_80173164;
extern s16 D_801D7778[2][8];
extern u8 D_801D35A9, D_80173152, D_80173153, D_80173154, D_8015055C, D_8012D968;
extern s32 D_801733A8, D_8007C480, D_801D75F8, D_8012CD20, D_801E9210, D_801E90E0, D_8012CD88, D_801D7E38;
extern s32 D_8012CF50, D_801E9230, D_801E9220, D_801734D8, D_801D7EB0, D_801D8358, D_8012CF68;
extern void *D_801733D8;
extern u8 D_8005A44C[], D_8005CC4C[], D_801E91F0[], D_801D7810[];
extern u8 D_80070F44[], D_80070FEC[], D_80071784[], D_8007113C[], D_800711E4[], D_80071094[];
void SetDispMask(s32); void track_viewer_frame(void); void sound_loops_update(void); void race_leave(s32);
void menu_music_reset(void); void menu_music_delay_start(void); void menu_music_demo(void); void sfx_start(s32);
void cd_music_request_pause(void); void cd_music_play(void); void hud_draw_pause_menu(s32); void hud_draw_start_signal(s32);
void hud_draw_game_over(s32); void camera_update(s32, Car *); void game_draw_hud(void); void engine_sound_update(void);
void track_render(void); void world_objects_draw(void); void scenery_render(void); void rivals_draw(void);
void heli_draw(void); void plane_draw(void); void path_objects_draw(void); void cones_draw(void);
void sky_draw(void); void camera_intro_update(Car *, s32); void car_start_launch(Car *); void race_music_start(void);
void car_update(Car *); void race_countdown_sfx(s32); s32 time_frames_to_ms(s32, s32); void player_race_update(Car *);
void cd_music_seek(s32); void race_goal_setup(void); void sfx_keyoff_all(void); void cd_music_set_fade(s32);
void camera_finish_update(Car *, s32); void camera_time_over_set(s32); void crowd_sound_update(Car *); s32 car_wrong_way(Car *);
void hud_draw_wrong_way(s32); void screen_fade_draw(s32, s32); void track_cells_visible(void); void SetRotMatrix(void *);
s32 addnodiv_mirrored(s32, void *, void *, s32); s32 track_draw_fog(s32, void *, void *, s32); s32 track_draw(s32, void *, void *, s32);
void SetFarColor(s32, s32, s32); void scenery_list_draw(void *); void scenery_list_draw_fog(void *); void scenery_list_draw_near(void *);
void scenery_list_draw_subdiv(void *); void rivals_update(void); void car_draw(Car *, s32); void heli_update(void);
void plane_update(void); void path_objects_update(void); void cones_update(void); void fog_script_update(void);
void race_record_update(void); void tunnel_update(Car *); s32 dr_env_add_clipped(s32, s32, s32, s32);
#define SP GADDR(s32 *, 0x1F800000)   /* SP[0]: the primitive cursor */
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void game_race_loop(void)
{
    s32 a, b, f, h, i;
    s32 y HOST_INIT_SAVED(0x28);   /* in $s4; unset while D_801734D8 counts down: the caller's $s4 */
    Car *c;
    Car *p = &D_8007C258;

    if (D_80173310++ == 2)
        SetDispMask(1);
    if (D_8007C210 == 0) {
        track_viewer_frame();
        return;
    }
    sound_loops_update();
    if (D_801D9060 >= 1 && D_801D9060 <= 3 && (D_801D35AE & 0x800)) {
        D_801D77D0 = !D_801D77D0;
        if (D_801D77D0) {
            D_801733A8 = 0;
            sfx_start(0x24);
        } else if (D_801733A8 == 2) {
            race_leave(6);
            menu_music_reset();
            menu_music_delay_start();
            menu_music_demo();
            D_801D77C0 = 0;
        } else if (D_801733A8 == 1)
            race_leave(0);
        else
            sfx_start(0x24);
        if (D_801D9060 >= 2) {
            if (D_801D77D0)
                cd_music_request_pause();
            else
                cd_music_play();
        }
    }
    if (D_801D77D0) {
        if ((D_801D35AE & 0x1000) && D_801733A8 > 0) {
            D_801733A8--;
            sfx_start(0x1F);
        }
        if ((D_801D35AE & 0x4000) && D_801733A8 < 2) {
            D_801733A8++;
            sfx_start(0x1F);
        }
        D_80173310--;
        hud_draw_pause_menu(D_801733A8);
        switch (D_801D9060) {
        case 1:
            hud_draw_start_signal(D_80173310);
            break;
        case 2:
            hud_draw_start_signal(D_80173310);
            break;
        case 5:
            a = D_801D75F8 - 0xDF;
            if (a < 0)
                a = 0;
            hud_draw_game_over(a);
            break;
        }
        camera_update(D_8007C480, D_8007C248);
        game_draw_hud();
        engine_sound_update();
        track_render();
        world_objects_draw();
        scenery_render();
        rivals_draw();
        heli_draw();
        plane_draw();
        path_objects_draw();
        cones_draw();
        sky_draw();
        return;
    }
    if (D_801D9060 >= 2 && (D_801D35AE & D_801D7778[D_801D35A9 == 0x23][6]))
        D_8007C480 = D_8007C480 == 1 ? 3 : 1;
    D_8007B1E8++;
    if (D_8012CF58)
        D_8012CF58--;
    switch (D_801D9060) {
    case 0:
        if (D_80173310 >= 90)
            D_801D9060 = 1;
        camera_intro_update(D_8007C248, D_80173310);
        break;
    case 1:
        if (D_80173310 >= 211) {
            car_start_launch(p);
            D_801D9060 = 2;
            race_music_start();
        }
        car_update(p);
        camera_update(1, D_8007C248);
        race_countdown_sfx(D_80173310);
        hud_draw_start_signal(D_80173310);
        break;
    case 2:
        if (D_80173310 == 300) {
            if (p->pos < 0x4300)
                sfx_start(0);
            D_801E9210 = D_8007C210 < 3 ? 1 : 2;
        }
        D_8012CD20--;
        car_update(p);
        camera_update(D_8007C480, D_8007C248);
        hud_draw_start_signal(D_80173310);
        if (D_801733B8) {
            if (D_8007C210 < 3)
                a = SEC(p->pos) == 0xB000;
            else
                a = SEC(p->pos) == 0x12200;
            if (D_80173310 >= 601)
                a = 1;
        } else
            a = (p->pos & 0xFF00) == 0x3500;
        if (a) {
            D_801D9060 = 3;
            if (D_8007C210 < 3)
                D_801733D8 = D_8005A44C;
            else {
                D_801E90E0 = 0x170;
                D_801733D8 = D_8005CC4C;
            }
        }
        break;
    case 3:
        D_8012CD20--;
        f = p->lap;
        if (f > 0) {
            f--;
            p->u[f] = time_frames_to_ms(++p->t[f], 0);
            D_8012CD88++;
        }
        player_race_update(p);
        break;
    case 4:
        if ((D_801D75F8 & 1) && D_801D7E38 > 0)
            D_801D7E38 -= 2;
        if (D_801D75F8 == 60) {
            if (D_8012CF50)
                cd_music_seek(13);
            else
                cd_music_seek(11);
        }
        if (D_801D75F8-- < 0) {
            if (p->hCC == 1 && D_8012CF50 == 0)
                sfx_start(3);
            race_goal_setup();
            race_leave(0x1D);
            race_music_start();
        }
        car_update(p);
        camera_update(D_8007C480, D_8007C248);
        break;
    case 5:
    case 6:
        if (D_801D75F8-- < 0) {
            D_801D77C0 = 0;
            D_8012CDB8 = 0x80;
            D_801E91A0 = 0;
            race_leave(15);
        } else if (D_801D75F8 == 180) {
            sfx_keyoff_all();
            cd_music_play();
            cd_music_set_fade(0x7F);
        }
        car_update(p);
        camera_finish_update(D_8007C248, D_801D75F8);
        break;
    }
    if (D_801D9060 < 5 && D_8012CD20 < -59) {
        cd_music_seek(10);
        D_801E9230 = -0x4000;
        D_801E9220 = 0;
        D_801734D8 = 0xC3;
        D_801D9060 = D_801D9060 == 2 ? 6 : 5;
        D_801D75F8 = 0xFF;
        camera_time_over_set(D_801D9060);
    }
    crowd_sound_update(p);
    f = 0;
    if (car_wrong_way(p) && D_8007C248 == p)
        f = p->type != 1;
    if (f && D_801D9060 < 4) {
        hud_draw_wrong_way(D_8007C480 == 3 ? -24 : 0);
        if (D_801D9060 < 4 && p->spd > 400) {
            if (++D_801D7EB0 == 90) {
                sfx_start(16);
                D_801D7EB0 = -240;
            }
        } else
            D_801D7EB0 = 0;
    } else
        D_801D7EB0 = 0;
    if (D_801D9060 != 4 && D_8012CD20 == 120)
        sfx_start(15);
    if (D_801D9060 == 4) {
        a = 0x100 - ((D_801D75F8 + 30) << 8) / 90;
        b = 2;
        if (a < 0)
            a = 0;
        if (D_801D8358)
            b = 1;
        screen_fade_draw(a, b);
    } else if (D_801D9060 >= 5)
        hud_draw_game_over(D_801D75F8 - 0xDF);
    else
        game_draw_hud();
    engine_sound_update();
    track_cells_visible();
    SetRotMatrix(D_801E91F0);
    SP[0] = addnodiv_mirrored(SP[0], GADDR(void *, 0x1F800038), D_801D7810, 0x40);
    SP[0] = track_draw_fog(SP[0], GADDR(void *, 0x1F800038), D_801D7810, 0x40);
    SP[0] = track_draw(SP[0], GADDR(void *, 0x1F800038), D_801D7810, 0x40);
    SetFarColor(D_80173152, D_80173153, D_80173154);
    world_objects_draw();
    scenery_list_draw(D_80070F44);
    scenery_list_draw_fog(D_80070FEC);
    if (D_80173164) {
        scenery_list_draw_near(D_80071784);
        scenery_list_draw(D_8007113C);
    } else {
        scenery_list_draw_subdiv(D_800711E4);
        scenery_list_draw_fog(D_80071094);
    }
    rivals_update();
    for (i = 0, c = D_801E9250; i < 12; i++, c++) {
        if (c->flag && c->w58 == 1)
            car_draw(c, 0);
    }
    heli_update();
    plane_update();
    path_objects_update();
    cones_update();
    heli_draw();
    plane_draw();
    path_objects_draw();
    cones_draw();
    fog_script_update();
    sky_draw();
    race_record_update();
    tunnel_update(p);
    if (D_801D9060 >= 5) {
        if (D_801734D8)
            D_801734D8--;
        else {
            D_801E9220 += 52;
            D_801E9230 = D_801E9220 + D_801E9230;
            y = D_801E9230 / 256;
        }
        if (y < 0)
            y = 0;
        if (y > 120) {
            y = 120;
            D_801E9230 = 0x7800;
            D_801E9220 = -D_801E9220 / 5;
        }
        h = y;
        SP[0] = dr_env_add_clipped(D_8012CF68 + 0x70, SP[0], h, 240 - h * 2);
        D_8015055C = 1;
        D_8012D968 = 1;
    } else if (D_801D9060 == 0) {
        h = 128 - D_80173310 * 4;
        if (h > 120)
            h = 120;
        if (h < 0)
            h = 0;
        SP[0] = dr_env_add_clipped(D_8012CF68 + 0x70, SP[0], h, 240 - h * 2);
        D_8015055C = 1;
        D_8012D968 = 1;
    } else {
        D_8015055C = 0;
        D_8012D968 = 0;
    }
}
