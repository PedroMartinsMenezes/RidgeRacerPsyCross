/* 0x8002E710: Input: pad_config_apply with the saved types (digital D_8012D908, NeGcon D_8012D8D0) */
#include "rr.h"

int pad_config_apply();
extern short D_8012D8D0;
extern short D_8012D908;

void pad_config_apply_saved(void) {
    pad_config_apply(D_8012D908, D_8012D8D0);
}
