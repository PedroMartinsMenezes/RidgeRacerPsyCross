#include "rr.h"

typedef struct {
    char  pad0[0x82];
    short gear;                          /* +0x82, 1-based */
    int   rpm;                           /* +0x84 */
    char  pad2[0xA0 - 0x88];
    int   speed;                         /* +0xA0, km/h = speed * 160 / 146 / 8 */
    char  pad3[0xCC - 0xA4];
    short position;                      /* +0xCC */
} PlayerCar;

extern PlayerCar D_8007C258;             /* the player's car */
extern u_short   D_801D77D0;             /* tachometer frozen (?) */
extern int       D_801D7800;             /* smoothed RPM */
extern int       D_8012CD20;             /* race time (1/30 s) */
extern u_short   D_80173310;             /* BGM caption timer */
extern int       D_80173338;             /* BGM track */
extern char      D_801E9250[];           /* second map marker object (?) */

void hud_draw_position(int position);
void hud_draw_record_total(void);
void hud_draw_time(int time);
void hud_draw_lap_times(void *car);
void hud_draw_map_marker(void *obj);
void hud_draw_course_map(void);
void hud_add_static_prims(void);
void hud_draw_speed(int speed);
void hud_draw_tacho(int rpm);
void hud_draw_gear(int gear);
void hud_draw_position_total(void);
void hud_draw_bgm_title(int x, int y, int track, int t);

/* 0x8001B0CC: the race HUD. */
void game_draw_hud(void)
{
    PlayerCar *car = &D_8007C258;
    int time;

    if (D_801D77D0 == 0) {
        D_801D7800 = D_801D7800 + (D_8007C258.rpm - D_801D7800) / 4;
        if (D_801D7800 > 10000) D_801D7800 = 10000;
        if (D_801D7800 < 500) D_801D7800 = 500;
    }
    hud_draw_position(car->position);
    hud_draw_record_total();
    time = D_8012CD20;
    if (time < 0) time = 0;
    hud_draw_time(time);
    hud_draw_lap_times(car);
    hud_draw_map_marker(car);
    hud_draw_map_marker(D_801E9250);
    hud_draw_course_map();
    hud_add_static_prims();
    hud_draw_speed(car->speed * 160 / 146 / 8);
    hud_draw_tacho(D_801D7800);
    hud_draw_gear(car->gear - 1);
    hud_draw_position_total();
    if (D_80173310 > 300 && D_80173310 < 900)
        hud_draw_bgm_title(40, 216, D_80173338, D_80173310 - 300);
}
