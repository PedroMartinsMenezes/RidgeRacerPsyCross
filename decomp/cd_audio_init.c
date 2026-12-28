/* 0x80039D00: CD-DA: CD audio into the SPU (SsSetSerialAttr, SsSetSerialVol 0x7FFF), CdlSetmode, the mix levels D_801D35C0..C3 = 0x7F, 0, 0x7F, 0 (from game_main) */
#include "rr.h"

int CdControl();
int SsSetSerialVol();
int SsSetSerialAttr();
extern char D_80173428;
extern char D_801D35C0;
extern char D_801D35C1;
extern char D_801D35C2;
extern char D_801D35C3;
extern int D_801E9098;

void cd_audio_init(void) {
    char sp10;

    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7FFF, 0x7FFF);
    sp10 = 7;
    CdControl(0xE, &sp10, 0);
    D_80173428 = 1;
    D_801E9098 = 0;
    D_801D35C0 = 0x7F;
    D_801D35C1 = 0;
    D_801D35C2 = 0x7F;
    D_801D35C3 = 0;
}
