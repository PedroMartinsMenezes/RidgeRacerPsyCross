/* 0x8001FBC0: Time: (frames at 30 fps, add) -> milliseconds: frames / 30 * 1000 + frames % 30 * 100 / 3 + add */
#include "rr.h"

int time_frames_to_ms(int arg0, int arg1) {
    return ((arg0 / 30) * 0x3E8) + (((int) ((arg0 % 30) * 0x64) / 3) + arg1);
}
