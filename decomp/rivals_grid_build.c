/* 0x80020E4C: Rivals: (list) fills the grid list (12 cars, 24 bytes per course) from the per-course tables (D_80073560 / D_80073B00 by the extended flag, ...) */
/* From rr-decomp src/fn/func_80020E4C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef struct { s16 n; s16 pad; s32 e[1][6]; } Tbl;
extern u16 D_801D77B8;
extern s16 D_8007C210;
extern s32 D_80073560[][6], D_80073B00[][6], D_80073680[][6], D_80073C20[][6];
extern s32 D_800737A0[][6], D_80073D40[][6], D_800738C0[][6];
void rivals_grid_build(Tbl *p)
{
    s16 i, j;
    s16 rev;
    s16 mode;
    for (i = 0; i < p->n; i++) {
        for (j = 0; j < 6; j++) {
            rev = D_801D77B8;
            switch (D_8007C210) {
            case 1:
                if (rev == 0)
                    p->e[i][j] = D_80073560[i][j];
                else
                    p->e[i][j] = D_80073B00[i][j];
                break;
            case 2:
                if (rev == 0)
                    p->e[i][j] = D_80073680[i][j];
                else
                    p->e[i][j] = D_80073C20[i][j];
                break;
            case 3:
                if (rev == 0)
                    p->e[i][j] = D_800737A0[i][j];
                else
                    p->e[i][j] = D_80073D40[i][j];
                break;
            case 4:
                p->e[i][j] = D_800738C0[i][j];
                break;
            }
        }
    }
}
