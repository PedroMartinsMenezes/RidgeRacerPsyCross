/* 0x80013240: Rendering: the scenery lists D_80070F44.. through scenery_list_draw / _fog, then either _near + _draw (D_80173164 set) or _subdiv + _fog */
#include "rr.h"

int scenery_list_draw();
int scenery_list_draw_fog();
int scenery_list_draw_near();
int scenery_list_draw_subdiv();
extern int D_80070F44;
extern int D_80070FEC;
extern int D_80071094;
extern int D_8007113C;
extern int D_800711E4;
extern int D_80071784;
extern short D_80173164;

void scenery_render(void) {
    scenery_list_draw(&D_80070F44);
    scenery_list_draw_fog(&D_80070FEC);
    if (D_80173164 != 0) {
        scenery_list_draw_near(&D_80071784);
        scenery_list_draw(&D_8007113C);
        return;
    }
    scenery_list_draw_subdiv(&D_800711E4);
    scenery_list_draw_fog(&D_80071094);
}
