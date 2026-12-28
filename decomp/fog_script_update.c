/* 0x80025F74: Render: the timed fog colour script (16-byte steps from 0x80074048, by D_8012CD88 % 9000) lerped into SetFarColor */
/* From rr-decomp src/fn/func_80025F74.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[4]; } Colour;
typedef struct {            /* one step of the course's fog script, 0x10 bytes */
    s32    time;            /* the race frame it starts at (< 0: the end) */
    Colour far;
    u16    h8;
    u16    _A;
    u16    hC;
    u16    hE;
} FogStep;
typedef struct {
    s16    fading;          /* a colour fade is running */
    Colour far;             /* +2: the current far colour (b[3]: fog strength) */
    Colour from;            /* +6 */
    Colour to;              /* +A */
    s16    t, n, h12, depth, depth_from, depth_to;
} FogState;

extern FogState  D_80173150;
extern s32       D_8012CD88;    /* race frames */
extern FogStep  *D_80173340;    /* the next step */
extern FogStep  *D_80074048;    /* the first course's script */
void fog_transition_start(FogStep *s);
void SetFarColor(s32 r, s32 g, s32 b);

void fog_script_update(void)
{
    s16 t;
    s32 n, r, g, b;
    if (D_80173340->time == D_8012CD88 % 9000) {
        fog_transition_start(D_80173340++);
        if (D_80173340->time < 0) {
            D_80173340 = D_80074048 + 1;
        }
    }
    if (D_80173150.fading && D_80173150.t < D_80173150.n) {
        t = D_80173150.t + 1;
        n = D_80173150.n - t;
        r = (D_80173150.from.b[0] * n + D_80173150.to.b[0] * t) / D_80173150.n;
        g = (D_80173150.from.b[1] * n + D_80173150.to.b[1] * t) / D_80173150.n;
        b = (D_80173150.from.b[2] * n + D_80173150.to.b[2] * t) / D_80173150.n;
        D_80173150.far.b[0] = r;
        D_80173150.far.b[1] = g;
        D_80173150.far.b[2] = b;
        D_80173150.t = t;
        SetFarColor(D_80173150.far.b[0], D_80173150.far.b[1], D_80173150.far.b[2]);
        if (D_80173150.depth) {
            D_80173150.far.b[3] = (D_80173150.depth_from * n + D_80173150.depth_to * D_80173150.t) / D_80173150.n;
        }
        if (D_80173150.t == D_80173150.n && *(u16 *)D_80173150.far.b == 0x8080 && D_80173150.far.b[2] == 0x80) {
            D_80173150.fading = 0;      /* back to grey: done */
        }
    }
}
