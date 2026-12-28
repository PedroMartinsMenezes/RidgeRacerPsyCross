/* 0x80012E44: Rendering: track_cells_visible, SetRotMatrix(camera), then the three track renderers (addnodiv_mirrored, track_draw_fog, track_draw) into the OT through the packet cursor at 0x1F800000, SetFarColor with the course fog colour */
#include "rr.h"

int SetRotMatrix();
int track_cells_visible();
void *addnodiv_mirrored();
void *track_draw_fog();
void *track_draw();
int SetFarColor();
extern u_char D_80173152;
extern u_char D_80173153;
extern u_char D_80173154;
extern int D_801D7810;
extern int D_801E91F0;

/* The renderers' work area in the scratchpad (passed on as an address). */
#define TRACK_WORK 0x1F800038

void track_render(void) {
    void *p;

    track_cells_visible();
    SetRotMatrix(&D_801E91F0);
    p = addnodiv_mirrored(PRIM_CURSOR, TRACK_WORK, &D_801D7810, 0x40);
    PRIM_CURSOR = p;
    p = track_draw_fog(p, TRACK_WORK, &D_801D7810, 0x40);
    PRIM_CURSOR = p;
    PRIM_CURSOR = track_draw(p, TRACK_WORK, &D_801D7810, 0x40);
    SetFarColor(D_80173152, D_80173153, D_80173154);
}
