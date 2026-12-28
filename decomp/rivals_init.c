/* 0x80021048: Rivals: the 12 rival cars at the start: a random seed D_801D7608, the grid from the course tables (rivals_grid_build; D_80073160 on course 4), then per car track_points_select, rival_init_one, rival_speed_init, func_80020D6C; not on the music select screen (0x1A) */
/* From rr-decomp src/fn/func_80021048.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { s16 on; u8 pad[0x112]; } Rival;
typedef struct { s16 n; s16 pad; s32 e[12][6]; } Grid;
extern s32   D_801D7608;
extern void *D_801733D8;    /* the course's sections */
extern s32   D_801E90E0;    /* their number */
extern s16   D_8007C210;    /* the course */
extern s16   D_801D35D0;
extern s16   D_801E9240;    /* the black car races */
extern Rival D_801E9250[12];
extern u16   D_801D34F8;    /* the game screen */
extern s16   D_801D77B8;    /* driving direction */
extern s16   D_801733B8;    /* reversed course */
extern s32   D_80073130[], D_80073160[], D_80073190[];  /* the cars of each grid */
extern s16   D_801D7E58, D_8007C324;
s32  rand(void);
void rivals_grid_build(Grid *g);
void track_points_select(Rival *r);
void rival_init_one(Rival *r, s32 i, s32 *sel);
void rival_speed_init(Rival *r, s32 i, s32 *sel, Grid *g);
void rival_load_params(Rival *r, s32 i, s32 *sel);

/* the race's rivals: up to 11 (12 with the black car on course 4); for the music select demo
 * (screen 26) all 12 from their own grid */
void rivals_init(void)
{
    Grid tbl;
    void *seg;
    s32 len;
    Rival *car;
    s32 i, cnt, r;
    s32 *sel;

    r = rand();
    seg = D_801733D8;
    len = D_801E90E0;
    car = D_801E9250;
    cnt = 0;
    D_801D7608 = r;
    if (D_8007C210 == 4 && D_801D35D0 == 1) {
        D_801E9240 = 1;
    } else {
        D_801E9240 = 0;
    }
    if (D_801D34F8 != 26) {
        tbl.n = 12;
        D_801D77B8 = D_801733B8;
        sel = D_80073130;
        if (D_8007C210 == 4) {
            sel = D_80073160;
        }
        rivals_grid_build(&tbl);
        for (i = 0; i < 12; i++, car++) {
            track_points_select(car);
            car->on = 0;
            if (i == 11) {
                if (D_801E9240 == 1) {
                    car->on = 1;
                    cnt++;
                    rival_init_one(car, 11, sel);
                    rival_speed_init(car, 11, sel, &tbl);
                }
            } else if (sel[i] >= 0) {
                car->on = 1;
                cnt++;
                rival_init_one(car, i, sel);
                rival_speed_init(car, i, sel, &tbl);
            }
        }
        D_8007C324 = D_801D7E58 = cnt + 1;
    } else {
        D_801D77B8 = 0;
        for (i = 0, sel = D_80073190; i < 12; i++, car++) {
            track_points_select(car);
            if (sel[i] >= 0) {
                car->on = 0x25;
            } else {
                car->on = 0;
            }
            rival_init_one(car, i, sel);
            rival_load_params(car, i, sel);
        }
    }
    D_801733D8 = seg;
    D_801E90E0 = len;
}
