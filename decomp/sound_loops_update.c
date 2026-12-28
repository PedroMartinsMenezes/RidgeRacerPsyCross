/* 0x8003F26C: Sound, each race frame (game_race_loop @80014CA0): 9 continuous sounds (6-byte {voice, volume, pitch} at 0x801D354C..0x801D3582) with sound_loop_apply, and the keyed loops 0x2E (0x801D3540) / 0x2F (0x801D3546, restarts 4 frames after a stop, D_80173360) with sound_loop_keyed */
#include "rr.h"

int sound_loop_apply();
int sound_loop_keyed();
extern int D_801D3540;
extern int D_801D3546;
extern int D_801D354C;
extern int D_801D3552;
extern int D_801D3558;
extern int D_801D355E;
extern int D_801D3564;
extern int D_801D3570;
extern int D_801D3576;
extern int D_801D357C;
extern int D_801D3582;

void sound_loops_update(void) {
    sound_loop_apply(&D_801D354C);
    sound_loop_apply(&D_801D3570);
    sound_loop_apply(&D_801D355E);
    sound_loop_apply(&D_801D3564);
    sound_loop_apply(&D_801D3576);
    sound_loop_apply(&D_801D357C);
    sound_loop_apply(&D_801D3552);
    sound_loop_apply(&D_801D3558);
    sound_loop_apply(&D_801D3582);
    sound_loop_keyed(&D_801D3540, 0x2E, 1);
    sound_loop_keyed(&D_801D3546, 0x2F, 0);
}
