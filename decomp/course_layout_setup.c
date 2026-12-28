/* 0x800135B8: Race: (short, extended) the course's track positions: the texture bank zones (D_80173480 / D_80173488), D_801734B8, D_8012CDA0 and a dozen more trigger positions, the table D_80173180 and the point count D_801E90E0 (0x100), for the short course (course < 3) or the long one, extended or not; race_init and replay_demo_init */
#include "rr.h"

int track_pos_diff();
extern int D_8005F140;
extern int D_8005F2A0;
extern int D_8007C4F0;
extern int D_8012CDA0;
extern int D_8012D8D8;
extern int D_8012D8E0;
extern int D_8012D8E8;
extern int D_8012D940;
extern int D_8012D944;
extern int D_8012D948;
extern int D_8012D94C;
extern int *D_80173180;
extern int D_80173368;
extern int D_80173378;
extern int D_80173480;
extern int D_80173488;
extern int D_80173490;
extern int D_801734B8;
extern int D_801734C0;
extern int D_801D9030;
extern int D_801D9040;
extern int D_801E90E0;
extern int D_801E9210;
extern int D_801E9248;
extern int D_801E9F40;

void course_layout_setup(int arg0, int arg1) {
    int var_v0;
    int var_v0_2;

    if (arg0 != 0) {
        D_801734B8 = 0xA700;
        D_80173480 = 0xD00;
        if (arg1 != 0) {
            D_8012CDA0 = 0xB900;
            var_v0 = 0x6400;
        } else {
            D_8012CDA0 = 0x2700;
            var_v0 = 0x6800;
        }
        D_80173488 = var_v0;
        D_80173180 = &D_8005F140;
        D_801E90E0 = 0x100;
        D_801E9210 = 1;
        D_80173368 = 0xC570;
        D_801E9248 = 0xBBE0;
        D_80173378 = 0x9E00;
        D_801E9F40 = 0x9490;
        D_8012D8E0 = 0x1AB3;
        D_801D9030 = 0;
        D_8012D8E8 = 0x6F50;
        D_801D9040 = 0x6200;
        D_8012D8D8 = 0xAC00;
        D_8007C4F0 = -1;
        D_8012D940 = 0xED00;
        D_8012D944 = 0x9100;
        D_8012D948 = -1;
        D_8012D94C = -1;
    } else {
        D_801734B8 = 0x11600;
        D_801734C0 = 0x9F00;
        D_80173480 = 0xD00;
        if (arg1 != 0) {
            D_8012CDA0 = 0x12900;
            var_v0_2 = 0xD400;
        } else {
            D_8012CDA0 = 0x2700;
            var_v0_2 = 0xD800;
        }
        D_80173488 = var_v0_2;
        D_80173180 = &D_8005F2A0;
        D_801E90E0 = 0x170;
        D_801E9210 = 2;
        D_80173368 = 0x13570;
        D_801E9248 = 0x12BE0;
        D_80173378 = 0x10E00;
        D_801E9F40 = 0x10490;
        D_8012D8E0 = 0x1AB3;
        D_801D9030 = 0;
        D_8012D8E8 = 0xDE90;
        D_801D9040 = 0xD1D0;
        D_8012D8D8 = 0x11C00;
        D_8007C4F0 = 0x6300;
        D_8012D940 = 0x15D00;
        D_8012D944 = 0x10100;
        D_8012D948 = 0xAE00;
        D_8012D94C = 0x8000;
    }
    D_80173490 = track_pos_diff(D_80173480, D_80173488);
}
