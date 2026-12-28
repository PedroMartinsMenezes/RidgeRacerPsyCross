/* 0x8001CDBC: Menu music: asks for a track: seeks it now (cd_music_seek) and plays it 120 frames later, or queues it while a request is pending */
#include "rr.h"

int cd_music_seek();
extern int D_8007C518;
extern int D_801E90B0;

void menu_music_request(int arg0) {
    if (D_801E90B0 > 0) {
        D_8007C518 = arg0;
        return;
    }
    cd_music_seek(arg0);
    D_801E90B0 = 0x78;
    D_8007C518 = 0;
}
