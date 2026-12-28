/* 0x80015CD4: Disc: (IDX.HED data, from disc_load_game_files) D_801D82D0 = the cell index, mirror origin D_801733A0 = 0xF000, the track viewer's position D_801D7620 = 0 and fly speed D_8007C208 = -0x20, D_801D82C8 = 4 */
#include "rr.h"

extern int D_8007C208;
extern int D_801733A0;
extern int D_801D7620;
extern int D_801D82C8;
extern int D_801D82D0;

void track_idx_init(int arg0) {
    D_801733A0 = 0xF000;
    D_801D82D0 = arg0;
    D_801D7620 = 0;
    D_8007C208 = -0x20;
    D_801D82C8 = 4;
}
