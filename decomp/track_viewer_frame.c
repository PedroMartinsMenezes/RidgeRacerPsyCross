/* 0x80013BB8: Debug: the race screen's frame when the course D_8007C210 is 0 (track viewer): START toggles fly mode D_80173398 (on by default), triangle D_80173390; in fly mode up / down / circle change the fly speed D_8007C208 and track_viewer_fly moves the camera, else car_update drives the player and the camera copies it; then camera_matrix_build, track_render, world_objects_draw, scenery_render, sky_draw */
/* From rr-decomp src/fn/func_80013BB8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 h[2]; s32 w[3]; } M16;
extern u16 D_801D35AE, D_801D35AA; extern s16 D_80173398, D_80173390; extern s32 D_8007C208;
extern u8 D_8007C258[]; extern M16 D_8007C268, D_8007C278, D_801D9068, D_801D9078;
void track_viewer_fly(void); void car_update(void *); void camera_matrix_build(void); void track_render(void); void world_objects_draw(void); void scenery_render(void); void sky_draw(void);
void track_viewer_frame(void) {
    u16 b = D_801D35AE;
    u16 h;
    if (b & 0x800) D_80173398 = !D_80173398;
    if (b & 0x10) D_80173390 = !D_80173390;
    if (D_80173398) {
        h = D_801D35AA;
        if (h & 0x1000) D_8007C208--;
        if (h & 0x4000) D_8007C208++;
        if (h & 0x80) D_8007C208 = 0;
        track_viewer_fly();
    } else {
        car_update(D_8007C258);
        D_801D9068 = D_8007C268;
        D_801D9078 = D_8007C278;
    }
    camera_matrix_build();
    track_render();
    world_objects_draw();
    scenery_render();
    sky_draw();
}
