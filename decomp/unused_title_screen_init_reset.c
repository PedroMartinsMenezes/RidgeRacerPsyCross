/* 0x8001CFD0: Menu (unused, no caller): title_screen_init and D_80077144 = 0 */
#include "rr.h"

int title_screen_init();
extern int D_80077144;

void unused_title_screen_init_reset(void) {
    title_screen_init();
    D_80077144 = 0;
}
