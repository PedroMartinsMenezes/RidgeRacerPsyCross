/* 0x80031A64: Memory card: opens save i of the list (0x80173188, 24 bytes each), reads its two 0x100 blocks and applies them (card_data_unpack); 1 on success */
/* From rr-decomp src/fn/func_80031A64.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { char name[20]; s32 size; } DIRENTRY;   /* 0x18 */
extern DIRENTRY D_80173188[];     /* memory card directory (filled by the scan) */
extern char D_80077250[];         /* "bu00:%s" */
s32 open(char *path, s32 mode);
s32 read(s32 fd, void *buf, s32 n);
s32 close(s32 fd);
s32 sprintf(char *buf, const char *fmt, ...);
void card_data_unpack(u8 *data);  /* apply loaded save data */

/* load the save file #n from the memory card */
s32 card_load_file(s32 n) {
    char path[40];
    u8 header[0x100];
    u8 data[0x100];
    s32 fd, len;

    sprintf(path, D_80077250, D_80173188[n].name);
    fd = open(path, 1);
    if (fd < 0) {
        return 0;
    }
    len = read(fd, header, 0x100);
    if (len != 0x100) {
        return 0;
    }
    if (read(fd, data, 0x100) != len) {
        return 0;
    }
    close(fd);
    card_data_unpack(data);
    return 1;
}
