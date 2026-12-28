/* 0x8002B370: Replay: the demo replay's start (screen 8, at 0x80070EC4 in the screen table; replay_demo_update is screen 9). Without a recorded race (D_801D77C0 == 0) demo_drive_init instead; else: D_8012CD30 += 1, the course of the recording (D_80173478) as the current one, display off, gfx_init(0, 0, 0), the course loaded (course_layout_setup, race_lights_setup, course_env_setup), camera mode 3, the player car (D_8007C248 = 0x8007C258), obj_draw_setup(5), player_car_init, rivals_init, replay_frame_load(0), the texture bank (tex_bank_set), frame counter 0xFFFF, then screen 9. Reached when the title and the records screens time out (screen 8) */
/* From rr-decomp src/fn/func_8002B370.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 b[0x114]; } Car;
extern s16 D_801D77C0, D_8007C210, D_801733B8, D_801D9060, D_8012CDB8, D_801D34F8; extern u16 D_80173310;
extern s32 D_8012CD30, D_8012D008, D_80173478, D_8007C480, D_8012CDA0; extern u8 D_8007C258[]; extern u8 *D_8007C248; extern Car D_801E9250[];
void demo_drive_init(void); void SetDispMask(s32); void gfx_init(s32, s32, s32); void course_layout_setup(s32, s32); void race_lights_setup(void);
void course_env_setup(s32); void obj_draw_setup(s32); void player_car_init(void *); void rivals_init(void); void replay_frame_load(s32, void *, Car *); void tex_bank_set(s32);
void replay_demo_init(void) {
    if (!D_801D77C0) {
        demo_drive_init();
        return;
    }
    D_8012CD30++;
    D_8012D008 = D_8007C210;
    D_8007C210 = D_80173478;
    SetDispMask(0);
    gfx_init(0, 0, 0);
    course_layout_setup(D_8007C210 < 3, D_801733B8);
    D_801D9060 = 3;
    race_lights_setup();
    course_env_setup(D_8007C210 - 1);
    D_8007C480 = 0;
    D_8007C248 = D_8007C258;
    obj_draw_setup(5);
    player_car_init(D_8007C258);
    rivals_init();
    replay_frame_load(0, D_8007C258, D_801E9250);
    tex_bank_set(D_8012CDA0);
    D_8012CDB8 = 0x180;
    D_80173310 = 0xFFFF;
    D_801D34F8 = 9;
}
