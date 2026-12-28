/* 0x8003EF00: Sound: starts the race's continuous sounds at volume 0 in their slots (sfx 0x30, 0x35, 0x33 twice, 0x36, 0x37, 0x31, 0x32, 0x38: engine, tyres, wind, ...), which sound_loops_update then drives; race_init calls it when entered from screen 0 */
#include "rr.h"

short sfx_start();
int sfx_set_volume();
extern int D_80173360;
extern short D_801D3542;
extern short D_801D3548;
extern short D_801D354C;
extern short D_801D354E;
extern short D_801D3552;
extern short D_801D3554;
extern short D_801D3558;
extern short D_801D355A;
extern short D_801D355E;
extern short D_801D3560;
extern short D_801D3564;
extern short D_801D3566;
extern short D_801D3570;
extern short D_801D3572;
extern short D_801D3576;
extern short D_801D3578;
extern short D_801D357C;
extern short D_801D357E;
extern short D_801D3582;
extern short D_801D3584;

void sound_loops_start(void) {
    short temp_v0;
    short temp_v0_2;
    short temp_v0_3;
    short temp_v0_4;
    short temp_v0_5;
    short temp_v0_6;
    short temp_v0_7;
    short temp_v0_8;
    short temp_v0_9;

    temp_v0 = sfx_start(0x30);
    D_801D354C = temp_v0;
    D_801D354E = 0;
    sfx_set_volume(temp_v0, 0, 0);
    temp_v0_2 = sfx_start(0x35);
    D_801D3570 = temp_v0_2;
    D_801D3572 = 0;
    sfx_set_volume(temp_v0_2, 0, 0);
    temp_v0_3 = sfx_start(0x33);
    D_801D355E = temp_v0_3;
    D_801D3560 = 0;
    sfx_set_volume(temp_v0_3, 0, 0);
    temp_v0_4 = sfx_start(0x33);
    D_801D3564 = temp_v0_4;
    D_801D3566 = 0;
    sfx_set_volume(temp_v0_4, 0, 0);
    temp_v0_5 = sfx_start(0x36);
    D_801D3576 = temp_v0_5;
    D_801D3578 = 0;
    sfx_set_volume(temp_v0_5, 0, 0);
    temp_v0_6 = sfx_start(0x37);
    D_801D357C = temp_v0_6;
    D_801D357E = 0;
    sfx_set_volume(temp_v0_6, 0, 0);
    temp_v0_7 = sfx_start(0x31);
    D_801D3552 = temp_v0_7;
    D_801D3554 = 0;
    sfx_set_volume(temp_v0_7, 0, 0);
    temp_v0_8 = sfx_start(0x32);
    D_801D3558 = temp_v0_8;
    D_801D355A = 0;
    sfx_set_volume(temp_v0_8, 0, 0);
    temp_v0_9 = sfx_start(0x38);
    D_801D3582 = temp_v0_9;
    D_801D3584 = 0;
    sfx_set_volume(temp_v0_9, 0, 0);
    D_801D3542 = 0;
    D_801D3548 = 0;
    D_80173360 = 4;
}
