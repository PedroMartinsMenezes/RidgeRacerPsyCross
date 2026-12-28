/* 0x80032A24: Disc: printf File not found and exit */
#include "rr.h"

int exit();
int printf();
extern int D_800106FC;

void disc_fatal_error(void) {
    printf(&D_800106FC);
    exit();
}
