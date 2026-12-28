/* 0x8003B26C: Sound: (type, depth_l, depth_r) reverb off, then for type < 10 SsUtSetReverbType(type), reverb on and sfx_set_reverb_depth; race_init uses (4, 0, 0) */
#include "rr.h"

int sfx_set_reverb_depth();
int sfx_reverb_enable();
int SsUtSetReverbType();

void sfx_reverb_set(short arg0, short arg1, short arg2) {
    sfx_reverb_enable(0);
    if (arg0 < 0xA) {
        SsUtSetReverbType(arg0);
        sfx_reverb_enable(1);
        sfx_set_reverb_depth(arg1, arg2);
    }
}
