/* 0x8001483C: Race, the player each frame (called @8001534C): car_update, camera_update (mode D_8007C480), lap_line_check; when the laps are done (+0xD4 > D_801D35A0) the total time (lap times +0xF0..), the record at 0x8012CD38, the course clear flags D_801733C0 (all clear -> D_8012CF50 1 / 2), race state 4, music fade; then checkpoint_a_check / checkpoint_b_check (forward course) and race_voice_cues */
/* From rr-decomp src/fn/func_8001483C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s32 pad[2]; s32 pos; u8 pad2[0xC0]; s16 rank; u8 pad3[2]; s32 prev; s16 lap; u8 pad4[0x1A]; s32 laps[1]; } Car;
extern s32 D_8007C480, D_8007C248;
extern s32 D_801D35A0;
extern s32 D_801D77C8;
extern s32 D_8012D088;
extern s32 D_8012CD38[][2][4];
extern s16 D_801733B8;
extern s16 D_8007C210;
extern s32 D_801D8358, D_8012CF50;
extern s16 D_801733C0;
extern s16 D_801D77D8;
extern s16 D_801D9060;
extern s32 D_801D75F8;
void car_update(Car *);
void camera_update(s32, s32);
void lap_line_check(Car *);
void cd_music_set_fade(s32);
void checkpoint_a_check(Car *);
void checkpoint_b_check(Car *);
void race_voice_cues(Car *);
void player_race_update(Car *c)
{
    s32 i, t, bit;
    s32 *rec;
    car_update(c);
    camera_update(D_8007C480, D_8007C248);
    lap_line_check(c);
    if (c->lap > D_801D35A0) {
        t = 0;
        for (i = 0; i < D_801D35A0; i++)
            t += c->laps[i];
        D_801D77C8 = t;
        if (t < D_8012CD38[D_8012D088][D_801733B8][D_8007C210 - 1])
            D_8012CD38[D_8012D088][D_801733B8][D_8007C210 - 1] = t;
        D_801D8358 = 0;
        D_8012CF50 = 0;
        if (c->rank == 1) {
            if ((D_801733C0 & 0xF) == 0xF && D_8007C210 == 4)
                D_801D77D8 = 1;
            bit = D_8007C210 - 1;
            if (D_801733B8 == 1)
                bit = D_8007C210 + 3;
            if (!((D_801733C0 >> bit) & 1)) {
                D_801733C0 |= 1 << bit;
                D_801D8358 = 1;
                if ((D_801733C0 & 0xFF) == 0xFF)
                    D_8012CF50 = 2;
                else if ((D_801733C0 & 0xFF) == 0xF)
                    D_8012CF50 = 1;
                else
                    D_8012CF50 = 0;
            }
        }
        D_801D9060 = 4;
        D_801D75F8 = 120;
        cd_music_set_fade(-2);
    }
    if (D_801733B8 == 0) {
        checkpoint_a_check(c);
        if (D_8007C210 >= 3)
            checkpoint_b_check(c);
    }
    race_voice_cues(c);
    c->prev = c->pos;
}
