/* 0x8003D9B0: Test mode page 3: BACK UP CARD TEST: the record tables, up formats the card, down creates bu00:TEST, left lists its files (printf) */
/* From rr-decomp src/fn/func_8003D9B0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 name[4]; s32 time; s32 car; } Rec;
typedef struct DirEntry {   /* Psy-Q struct DIRENTRY */
    char name[20];
    s32  attr;
    s32  size;
    GPTR(struct DirEntry) next;
    s32  head;
    char system[4];
} DirEntry;
extern u16 D_801D35A8[];            /* pad: [3] pressed this frame */
extern s32 D_801E9178;              /* the test mode page */
extern Rec D_8007C488[];            /* the records */
extern s32 D_8012CD38[][2][4];      /* best totals per course */
extern s32 D_801D7628[][2][4];      /* best laps per course */
extern char D_80010800[], D_800108D0[], D_800108E4[], D_800108F0[], D_80010908[], D_80010914[], D_8001092C[], D_80010938[];
extern char D_800753F8[], D_80077334[], D_8007733C[];
void hud_label(s32 x, s32 y, char *text, s32 colour);
char *time_format(char *buf, s32 t);
s32  format(char *dev);
s32  open(char *path, s32 mode);
s32  close(s32 fd);
s32  sprintf(char *buf, const char *fmt, ...);
s32  printf(const char *fmt, ...);
DirEntry *firstfile(char *pattern, DirEntry *d);
DirEntry *nextfile(DirEntry *d);

/* test mode page BACK UP CARD: the records, Up formats the card, Down creates a file,
 * Left lists the card's files (printf) */
void test_mode_card(void)
{
    char buf[40];
    char t1[40];
    char t2[40];
    DirEntry dir;
    s32 i, y, fd;
    char *a;

    hud_label(0x20, 0xC8, D_80010800, 0x7F);
    if (D_801D35A8[3] & 0x800) {
        D_801E9178 = 0;
    }
    hud_label(0x58, 0x20, D_800108D0, 100);
    for (i = 0, y = 0x30; i < 6; y += 8, i++) {
        sprintf(buf, D_800108E4, i, time_format(t1, D_8007C488[i].time), D_8007C488[i].name);
        hud_label(0x20, y, buf, 100);
    }
    for (i = 0, y = 0x78; i < 4; i++, y += 8) {
        /* the address of the row as the time: what the original passes */
        a = time_format(t1, GUEST(D_8012CD38[i]));
        sprintf(buf, D_800108E4, i, a, time_format(t2, GUEST(D_801D7628[i])));
        hud_label(0x20, y, buf, 100);
    }
    if (D_801D35A8[3] & 0x1000) {
        sprintf(D_800753F8, D_800108F0, format(D_80077334));
    }
    if (D_801D35A8[3] & 0x4000) {
        fd = open(D_80010908, 0x10200);
        sprintf(D_800753F8, D_80010914, fd, close(fd));
    }
    if (D_801D35A8[3] & 0x8000) {
        if (firstfile(D_8007733C, &dir)) {
            i = 0;
            do {
                printf(D_8001092C, i++, &dir);
            } while (nextfile(&dir));
        } else {
            printf(D_80010938);
        }
    }
    hud_label(0x10, 0xA0, D_800753F8, 100);
}
