/* 0x8003EE20: Sound: sfx_keyoff_all, then the 12 loop sound slots (D_801D3540.., 6 bytes each) emptied (voice -1) with volume 0x1E00; called by race_init */
#include "rr.h"

int sfx_keyoff_all();
extern short D_801D3540;
extern short D_801D3544;
extern short D_801D3546;
extern short D_801D354A;
extern short D_801D354C;
extern short D_801D3550;
extern short D_801D3552;
extern short D_801D3556;
extern short D_801D3558;
extern short D_801D355C;
extern short D_801D355E;
extern short D_801D3562;
extern short D_801D3564;
extern short D_801D356A;
extern short D_801D356E;
extern short D_801D3570;
extern short D_801D3574;
extern short D_801D3576;
extern short D_801D357A;
extern short D_801D357C;
extern short D_801D3580;
extern short D_801D3582;
extern short D_801D3586;

void sfx_reset_all(void) {
    sfx_keyoff_all();
    D_801D3540 = -1;
    D_801D3546 = -1;
    D_801D354C = -1;
    D_801D3552 = -1;
    D_801D3558 = -1;
    D_801D355E = -1;
    D_801D3564 = -1;
    D_801D356A = -1;
    D_801D3570 = -1;
    D_801D3576 = -1;
    D_801D357C = -1;
    D_801D3582 = -1;
    D_801D3544 = 0x1E00;
    D_801D354A = 0x1E00;
    D_801D3550 = 0x1E00;
    D_801D3556 = 0x1E00;
    D_801D355C = 0x1E00;
    D_801D3562 = 0x1E00;
    D_801D356E = 0x1E00;
    D_801D3574 = 0x1E00;
    D_801D357A = 0x1E00;
    D_801D3580 = 0x1E00;
    D_801D3586 = 0x1E00;
}
