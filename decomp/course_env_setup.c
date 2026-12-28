/* 0x80025D9C: Race: (course - 1) the course's environment from the table D_80074048: the fog colour D_80173152 (SetFarColor; D_80173150 set when it is not neutral 0x80), a value D_80173162, and the scenery variant flag D_80173164 (scenery_render) with its parameters */
/* From rr-decomp src/fn/func_80025D9C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[4]; } Colour;
typedef struct {            /* one step of the course's fog script, 0x10 bytes */
    u8     _0[4];
    Colour far;             /* +4: the far colour */
    u16    h8;
    u16    _A;
    u16    hC;
    u16    hE;              /* bit 15 clear: a fade */
} FogStep;
typedef struct {
    s16    changed;         /* far colour not grey */
    Colour far;             /* +2 */
    Colour l6;
    Colour lA;
    s16    hE, h10, h12, fading, h16, h18;
} FogState;
typedef struct { s16 h0; u16 w2; } FogHead;

extern FogState       D_80173150;
extern FogStep       *D_80074048[];   /* each course's script */
extern FogStep       *D_80173340;     /* the next step */
void SetFarColor(s32 r, s32 g, s32 b);

void course_env_setup(s32 course) {
    D_80173340 = D_80074048[course];
    D_80173150.far = D_80173340->far;
    D_80173150.h12 = D_80173340->hC;
    D_80173150.h10 = 0;
    D_80173150.hE = 0;
    if ((D_80173150.fading = (D_80173340->hE >> 15) ^ 1)) {
        D_80173150.h16 = D_80173150.far.b[3];
        D_80173150.h18 = D_80173340->hE;
    }
    D_80173340++;
    D_80173150.changed = (((FogHead *)&D_80173150)->w2 != 0x8080 || D_80173150.far.b[2] != 0x80);
    SetFarColor(D_80173150.far.b[0], D_80173150.far.b[1], D_80173150.far.b[2]);
}
