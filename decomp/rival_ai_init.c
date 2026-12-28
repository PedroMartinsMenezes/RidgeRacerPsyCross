/* 0x800205E4: Rivals: (ai, index, kind) a rival's AI state at the start: lane / target defaults, cars 0..4 and 5..11 set apart, car 11 its own values */
#include "rr.h"

/* A rival's AI block; only the fields set here, named by offset. */
typedef struct {
    char  pad00[0x30];
    int   unk30, unk34;                                         /* +0x30 */
    short unk38, unk3A, unk3C, unk3E, unk40, unk42, unk44, unk46; /* +0x38 */
    short unk48, unk4A, unk4C, unk4E, unk50, unk52, unk54, unk56; /* +0x48 */
    int   unk58, unk5C, unk60, unk64, unk68, unk6C, unk70, unk74; /* +0x58 */
    int   unk78, unk7C, unk80, unk84, unk88;                    /* +0x78 */
    short unk8C, unk8E;                                         /* +0x8C */
    int   unk90, unk94, unk98;                                  /* +0x90 */
} RivalAI;

void rival_ai_init(RivalAI *ai, int index, int kind) {
    ai->unk38 = 0;
    if ((u_int) (kind - 4) < 4U) {
        ai->unk38 = 1;
    }
    ai->unk3A = 0x14;
    ai->unk3C = 0;
    ai->unk3E = -1;
    ai->unk40 = -1;
    ai->unk46 = 0;
    ai->unk4C = -0x3C;
    ai->unk4E = 0;
    ai->unk50 = 0;
    ai->unk42 = -3;
    ai->unk54 = 0;
    ai->unk56 = 0;
    ai->unk58 = 0;
    if (index < 5) {
        ai->unk44 = 0;
        ai->unk4A = -1;
    } else {
        ai->unk44 = 1;
        ai->unk4A = 0;
    }
    if (index == 0xB) {
        ai->unk56 = 1;
        ai->unk4A = -2;
        ai->unk4E = -1;
        ai->unk3C = -1;
    }
    ai->unk60 = 0;
    ai->unk5C = 0;
    ai->unk64 = 0;
    ai->unk8E = 0;
    ai->unk8C = 0;
    ai->unk98 = 0;
    ai->unk94 = 0;
    ai->unk90 = 0;
    ai->unk8E = 0;
    ai->unk74 = 0;
    ai->unk70 = 0;
    ai->unk7C = 0;
    ai->unk78 = 0;
    ai->unk80 = 0;
    ai->unk84 = 0;
    ai->unk88 = 0;
    ai->unk30 = 0;
    ai->unk34 = 0;
}
