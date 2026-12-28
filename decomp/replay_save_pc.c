/* 0x8002B238: Debug: writes the recorded replay to the PC as C text, sim:replay.dat (0x%02x lines, 1800 frames of 40 bytes); returns 0 when the file does not open (test mode SAVE REPLAY) */
/* From rr-decomp src/fn/func_8002B238.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u8 *D_8007C4F8;      /* the replay's inputs */
extern u8 *D_80173180;
extern u8  D_8005F140[];    /* the built-in replay */
extern u8  D_801D77F0[];
extern char D_80010298[], D_800102A8[], D_800102CC[];
s32 open(char *path, s32 mode);
s32 write(s32 fd, void *buf, s32 n);
s32 close(s32 fd);
s32 sprintf(char *buf, const char *fmt, ...);

/* test mode SAVE REPLAY: the replay as text to sim:replay.dat (the SN dev kit's host file system) */
s32 replay_save_pc(void) {
    char buf[0x69798];
    u8 *src = D_8007C4F8;
    s32 fd = open(D_80010298, 0x200);
    char *p;
    s32 i;
    u32 j;
    if (fd == -1) {
        return 0;
    }
    sprintf(buf, D_800102A8, D_80173180 != D_8005F140, 0, D_801D77F0[0], D_801D77F0[1]);
    p = buf + 0x18;
    for (i = 0; i < 1800; i++) {
        for (j = 0; j < 40; j++) {
            sprintf(p, D_800102CC, *src++);
            p += 6;
        }
        p[-1] = '\n';
    }
    write(fd, buf, 0x69798);
    close(fd);
    return 1;
}
