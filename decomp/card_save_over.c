/* 0x800319D4: Memory card: renames the chosen save to the current card_file_name and writes it again (card_file_write) */
/* From rr-decomp src/fn/func_800319D4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { char name[24]; } SaveEntry;
extern SaveEntry D_80173158[];
extern s32  D_8007C4D0;     /* the selected save */
extern char D_80077250[];   /* "bu00:%s" */
s32 sprintf(char *buf, const char *fmt, ...);
s32 rename(char *from, char *to);
void card_file_name(char *path);
s32  card_file_write(char *path, u8 *header, s32 hsize, u8 *data, s32 dsize);

/* overwrite the selected save: rename it to the new name (new time / progress) then rewrite it */
s32 card_save_over(void) {
    char path[40];
    u8 header[0x100];
    u8 data[0x100];
    char old[40];
    card_file_name(path);
    sprintf(old, D_80077250, D_80173158[D_8007C4D0].name);
    if (rename(old, path) == 0) {
        return 0;
    }
    return card_file_write(path, header, 0x100, data, 0x100);
}
