/* 0x80032948: Disc: (CdlFILE, buffer) reads a file (CdlSetloc, CdRead, CdReadSync) with a loading frame (loading_frame_draw / _flip) around each step, up to 10 tries; returns its size */
#include "rr.h"

int CdControl();
int CdRead();
int loading_frame_flip();
int loading_frame_draw();
int CdReadSync();

int cd_read_file(CdlFILE *fp, u_long *buf) {
    int r;
    int tries;
    u_int sectors;

    tries = 0;
    sectors = (fp->size + 0x7FF) >> 11;
loop_1:
    loading_frame_draw();
    loading_frame_flip();
    CdControl(2, &fp->pos, 0);
    loading_frame_draw();
    loading_frame_flip();
    CdRead(sectors, buf, 0x80);
    do {
        loading_frame_draw();
        loading_frame_flip();
        r = CdReadSync(1, 0);
    } while (r > 0);
    if (r != 0) {
        tries += 1;
        if (tries < 10) {
            goto loop_1;
        }
    }
    loading_frame_draw();
    loading_frame_flip();
    return fp->size;
}
