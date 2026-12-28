/* 0x8002D11C: Loading minigame (unused): returns its frame counter (*D_80173148) */
#include "rr.h"

extern int *D_80173148;

int unused_galaxian_frame(void) {
    return *D_80173148;
}
