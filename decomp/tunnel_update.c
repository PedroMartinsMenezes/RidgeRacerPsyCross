/* 0x80013200: Sound: (car) tunnel_reverb_update, and the 0x801D3584 sound loop volume (0x64 when D_8012CF58 >= 0x88) */
#include "rr.h"

int tunnel_reverb_update();
extern short D_8012CF58;
extern short D_801D3584;

void tunnel_update(int *car) {
    tunnel_reverb_update(car);
    D_801D3584 = ((D_8012CF58 < 0x88) - 1) & 0x64;
}
