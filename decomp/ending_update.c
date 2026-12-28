/* 0x8003F5A8: Screen 0x26: the ending: ending_cars_place, the camera between the path's keys (camera_look_at), the music faded at 1620 and track 12 at 1770, fade out from 1710, ending_credits_draw, the course drawn; after the last key screen 0xD (name entry) */
/* From rr-decomp src/fn/func_8003F5A8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 n; VECTOR p0, p1, a0, a1; } CamKey;   /* the ending camera's path */
extern u16     D_801D77D0;
extern u16     D_80173310;  /* frames since the ending started */
extern u16     D_8007B1E8;  /* frame counter */
extern s32     D_801733C8;  /* time left in the key (<< 8) */
extern s32     D_8012CFA0;
extern CamKey *D_8012CF98;  /* the key */
extern s16     D_8012CDB8, D_801D34F8;
extern u16     D_801E9250[];
void SetDispMask(s32 mask);
void ending_cars_place(void *p);
void cd_music_set_fade(s32 step);
void cd_music_seek(s32 track);
void camera_look_at(VECTOR *pos, VECTOR *ang);
void screen_fade_draw(s32 a, s32 t);
void ending_credits_draw(s32 y);
void track_render(void);
void world_objects_draw(void);
void scenery_render(void);
void rivals_draw(void);
void sky_draw(void);

/* screen 0x26: the ending: the cars, the camera along its keys, the credits, the music, the fade */
void ending_update(void)
{
    VECTOR pos;
    VECTOR ang;
    CamKey *k;
    s32 t, v;
    if (D_801D77D0 == 0) {
        D_80173310++;
        D_8007B1E8++;
        if (D_80173310 == 8) {
            SetDispMask(1);
        }
        ending_cars_place(D_801E9250);
        D_801733C8 = D_801733C8 * 1270 / 1280;
        if (D_801733C8 <= 0x800) {
            D_8012CF98++;
            D_801733C8 = D_8012CF98->n << 8;
            if (D_8012CF98->n < 0) {        /* the last key: on to screen 0xD */
                D_8012CDB8 = 0x80;
                D_801D34F8 = 13;
            }
        }
        if (D_80173310 == 0x654) {
            cd_music_set_fade(-1);
        }
        if (D_80173310 == 0x6EA) {
            cd_music_seek(12);
            D_8012CFA0 = 1;
        }
    }
    k = D_8012CF98;
    t = D_801733C8 / 4;
    pos.vx = (t * k->p0.vx + (k->n * 64 - t) * k->p1.vx) / k->n / 64;
    pos.vy = (t * k->p0.vy + (k->n * 64 - t) * k->p1.vy) / k->n / 64;
    pos.vz = (t * k->p0.vz + (k->n * 64 - t) * k->p1.vz) / k->n / 64;
    ang.vx = (t * k->a0.vx + (k->n * 64 - t) * k->a1.vx) / k->n / 64;
    ang.vy = (t * k->a0.vy + (k->n * 64 - t) * k->a1.vy) / k->n / 64;
    ang.vz = (t * k->a0.vz + (k->n * 64 - t) * k->a1.vz) / k->n / 64;
    camera_look_at(&pos, &ang);
    if (D_80173310 >= 0x6AF) {
        v = (D_80173310 - 0x6AE) * 3;
        if (v > 0x140) {
            v = 0x140;
        }
        screen_fade_draw(v, 2);
    }
    ending_credits_draw(D_80173310);
    track_render();
    world_objects_draw();
    scenery_render();
    rivals_draw();
    sky_draw();
}
