/* 0x8002FAC8: Menu: the button configuration screen's start (screen 0x15 of the table at 0x80070EA4; key_config_menu is screen 0x16): display off, gfx_init(0, 0, 0), key_config_lights, obj_draw_setup(4), the controller model's turn (D_801E91E0) and the menu state cleared, the current types kept to cancel to (D_8012CDD8 = digital pad type D_8012D908, D_8012CDC0 = NeGcon type D_8012D8D0), then screen 0x16 */
#include "rr.h"

int SetDispMask();
int gfx_init();
int key_config_lights();
int obj_draw_setup();
extern u_short D_8012CDC0;
extern u_short D_8012CDD8;
extern u_short D_8012D8D0;
extern u_short D_8012D908;
extern short D_80173310;
extern short D_801D34F8;
extern int D_801D9050;
extern int D_801E9168;
extern int D_801E91D8;
extern int D_801E91E0;

void key_config_menu_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    key_config_lights();
    obj_draw_setup(4);
    D_80173310 = 0;
    D_801E91E0 = 0;
    D_801E91D8 = 0;
    D_801E9168 = 0;
    D_801D9050 = 0;
    D_801D34F8 = 0x16;
    D_8012CDD8 = D_8012D908;
    D_8012CDC0 = D_8012D8D0;
}
