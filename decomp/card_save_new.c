/* 0x80031910: Memory card: a new save named by card_file_name (unless that name is on the card already), created with 2 blocks and written (card_file_write) */
/* From rr-decomp src/fn/func_80031910.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { char name[20]; s32 size; } DIRENTRY;
extern DIRENTRY D_80173188[];
extern s16 D_8012CFD8;            /* number of files found by the last scan */
s32 open(char *path, s32 mode);
s32 close(s32 fd);
s32 strcmp(const char *a, const char *b);
void card_file_name(char *path);   /* "bu00:BISLPS-00001..." */
s32 card_file_write(char *path, u8 *header, s32 hsize, u8 *data, s32 dsize);

/* create the save file (fails if it already exists) and write it */
s32 card_save_new(void) {
    char path[40];
    u8 header[0x100];
    u8 data[0x100];
    s32 i, fd;

    card_file_name(path);
    for (i = 0; i < D_8012CFD8; i++) {
        if (strcmp(path + 5, D_80173188[i].name) == 0) {
            return 0;
        }
    }
    fd = open(path, 0x10200);       /* O_CREAT, one block */
    if (fd < 0) {
        return -1;
    }
    close(fd);
    return card_file_write(path, header, 0x100, data, 0x100);
}
