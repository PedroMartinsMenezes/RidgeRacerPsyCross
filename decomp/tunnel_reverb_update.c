/* 0x80013184: Sound: reverb depth 0x46 in a tunnel (tunnel_factor_at of the car), 0 out of it */
#include "rr.h"

int tunnel_factor_at();
int sfx_set_reverb_depth();
extern int D_8012CDC8;

void tunnel_reverb_update(int *car) {
    int in_tunnel;

    in_tunnel = tunnel_factor_at(car[8 / 4]);
    if (in_tunnel != 0) {
        if (D_8012CDC8 == 0) {
            sfx_set_reverb_depth(0x46, 0x46);
        }
    } else if (D_8012CDC8 != 0) {
        sfx_set_reverb_depth(0, 0);
    }
    D_8012CDC8 = in_tunnel;
}
