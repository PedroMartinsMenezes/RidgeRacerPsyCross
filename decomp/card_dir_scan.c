/* 0x80031BD8: Memory card: reads the card directory (firstfile / nextfile) into the list 0x80173188 (count D_8012CFD8), keeping the game's saves (card_name_is_save) and the best one (card_name_time) */
/* From rr-decomp src/fn/func_80031BD8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct DirEntry {   /* Psy-Q struct DIRENTRY */
    char name[20];
    s32  attr;
    s32  size;
    GPTR(struct DirEntry) next;
    s32  head;
    char system[4];
} DirEntry;
typedef struct { char name[20]; char end; char pad[3]; } SaveEntry;   /* 0x18 */
extern SaveEntry D_80173188[];   /* save files found on the card */
extern char D_80077258[];        /* "bu00:BISLPS-00001*" */
extern char D_80077260[];        /* "bu00:" */
extern s16 D_8012CFD8;           /* number of save files */
extern s16 D_80173330;           /* index of the best one */
extern u32 D_80173328;           /* progress bits read from the file names */
DirEntry *firstfile(char *pattern, DirEntry *d);
DirEntry *nextfile(DirEntry *d);
s32 format(char *dev);
s32 card_name_is_save(DirEntry *d);   /* is it one of our files? */
s32 card_name_time(SaveEntry *e);     /* time encoded in the name */

/* scans the memory card for Ridge Racer save files (formats an unformatted card) */
void card_dir_scan(void) {
    DirEntry d;
    s32 best, t, n;
    s32 i, o;
    SaveEntry *e;
    char *nm;

    D_80173330 = -1;
    D_80173328 = 0;
    best = 0x7FFFFFFF;
    if (firstfile(D_80077258, &d) == 0) {
        format(D_80077260);
        D_8012CFD8 = 0;
        return;
    }
    n = 0;
    nm = d.name;
    e = D_80173188;
    do {
        if (card_name_is_save(&d)) {
            for (i = 0; i < 20; i++) e->name[i] = nm[i];
            D_80173188[n].end = 0;
            t = card_name_time(e);
            e++;
            if (t < best) {
                D_80173330 = n;
                best = t;
            }
            D_80173328 |= 1 << ((o = (D_80173188[n].name[18] - '0') * 10 - '0') + D_80173188[n].name[19]);
            n++;
        }
    } while (nextfile(&d));
    D_8012CFD8 = n;
}
