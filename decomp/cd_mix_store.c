/* 0x80039D88: CD-DA: (l->l, l->r, r->r, r->l) keeps the CD mix levels at D_801D35C0..C3 */
#include "rr.h"

extern char D_801D35C0;
extern char D_801D35C1;
extern char D_801D35C2;
extern char D_801D35C3;

void cd_mix_store(char arg0, char arg1, char arg2, char arg3) {
    D_801D35C0 = arg0;
    D_801D35C1 = arg1;
    D_801D35C2 = arg2;
    D_801D35C3 = arg3;
}
