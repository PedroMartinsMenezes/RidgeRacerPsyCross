/* 0x8001384C: Race: the race's start (screen 0 of the table at 0x80070EA4; game_race_loop is screen 1): display off; from screen 0 itself the race music (cd_music_seek(D_80173338 + 1)) and sound_loops_start with three 0x1E00 settings; sfx_reset_all, sfx_reverb_set(4, 0, 0), gfx_init(0, 0, 0), the course loaded (course_layout_setup, the track points D_801733D8 / count D_801E90E0: 0x100, or 0x170 for the long course when D_801733B8 is set, race_lights_setup, course_env_setup(course - 1)), the player car (player_car_init), the rivals (rivals_init), the helicopter (heli_reset, or heli_init on course 4) and the other moving objects (heli_phase_init, path_objects_init, anim_objects_init), race_record_init (not from screen 0x19), the car's texture bank (tex_bank_set), the counters cleared, the time limit TIME D_8012CD20 from the per-course table D_8005E90C / D_8005E914 (12 bytes each), the lap count D_801D35A0 (3, 2 on course 1), obj_draw_setup(5), then screen 1 */
/* From rr-decomp src/fn/func_8001384C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef struct { s16 h0, a, bonus, bonus2, h8, b; } Crs;
extern u16 D_801D34F8, D_801733C0;
extern s32 D_80173338, D_801E9210, D_801E90E0, D_8007C480, D_8007C260, D_8012CD88, D_801D7EB0, D_8012CDC8, D_801D35A0, D_8012CD20, D_8012D088;
extern s16 D_801D3586, D_801D3544, D_801D354A, D_8007C210, D_801733B8, D_80173164, D_80173150, D_801D35D0, D_801D9060, D_80173310, D_8007C508, D_8012CF58, D_801D77D0, D_8012CDB8;
extern void *D_801733D8, *D_8007C248;
extern u8 D_8005A44C[], D_8005CC4C[], D_8005B84C[], D_8007C258[];
extern Crs D_8005E90C[];
void SetDispMask(s32);
void cd_music_seek(s32);
void sfx_reset_all(void);
void sound_loops_start(void);
void sfx_reverb_set(s32, s32, s32);
void gfx_init(s32, s32, s32);
void course_layout_setup(s32, s32);
void race_lights_setup(void);
void course_env_setup(s32);
void player_car_init(void *);
void rivals_init(void);
void heli_init(void);
void heli_reset(void);
void heli_phase_init(void);
void path_objects_init(void);
void anim_objects_init(void);
void race_record_init(void);
void tex_bank_set(s32);
void obj_draw_setup(s32);
void race_init(void)
{
    SetDispMask(0);
    if (D_801D34F8 == 0)
        cd_music_seek(D_80173338 + 1);
    sfx_reset_all();
    if (D_801D34F8 == 0) {
        sound_loops_start();
        D_801D3586 = 0x1E00;
        D_801D3544 = 0x1E00;
        D_801D354A = 0x1E00;
    }
    sfx_reverb_set(4, 0, 0);
    gfx_init(0, 0, 0);
    course_layout_setup(D_8007C210 < 3, D_801733B8);
    D_801E9210 = 0;
    if (D_801733B8) {
        if (D_8007C210 < 3) {
            D_801733D8 = D_8005A44C;
            D_801E90E0 = 0x100;
        } else {
            D_801733D8 = D_8005CC4C;
            D_801E90E0 = 0x170;
        }
    } else {
        D_801733D8 = D_8005B84C;
        D_801E90E0 = 0x100;
    }
    race_lights_setup();
    D_8007C480 = 1;
    D_8007C248 = D_8007C258;
    if (D_8007C210 == 0) {
        D_80173164 = 0;
        D_80173150 = 0;
    } else {
        course_env_setup(D_8007C210 - 1);
    }
    D_801D35D0 = (D_801733C0 & 0xF) == 0xF;
    player_car_init(D_8007C258);
    rivals_init();
    if (D_8007C210 == 4)
        heli_init();
    else
        heli_reset();
    heli_phase_init();
    path_objects_init();
    anim_objects_init();
    if (D_801D34F8 != 25)
        race_record_init();
    D_801D9060 = 0;
    tex_bank_set(D_8007C260);
    D_80173310 = 0;
    D_8012CD88 = 0;
    D_801D7EB0 = 0;
    D_8012CDC8 = 0;
    D_8007C508 = 0;
    D_801D35A0 = 3;
    if (D_801733B8)
        D_8012CD20 = D_8005E90C[D_8007C210 - 1].h8 * 30;
    else
        D_8012CD20 = D_8005E90C[D_8007C210 - 1].h0 * 30;
    D_8012CF58 = 0;
    if (D_8007C210 == 1)
        D_801D35A0--;
    if (D_801D35A0 <= 0)
        D_801D35A0 = 1;
    D_8012D088 = 0;
    obj_draw_setup(5);
    D_801D77D0 = 0;
    D_8012CDB8 = 0x180;
    D_801D34F8 = 1;
}
