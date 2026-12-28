/* 0x8002757C: Track: heading averaged over a track position +- 0x180 */
#include "rr.h"

int angle_lerp();
int track_heading_at();

int track_heading_avg(int arg0) {
    int temp_s0;
    int temp_s1;

    temp_s1 = track_heading_at(arg0);
    temp_s0 = angle_lerp(temp_s1, track_heading_at(arg0 - 0x180), 0x80);
    return angle_lerp(temp_s0, angle_lerp(temp_s1, track_heading_at(arg0 + 0x180), 0x80), 0x80);
}
