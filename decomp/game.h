/* game.h -- from rr-decomp (include/game.h), MIT License, Copyright (c) 2026 kazuyette (decomp/LICENSE.rr-decomp). */
#ifndef GAME_H
#define GAME_H
#include "common.h"
typedef struct { short m[3][3]; long t[3]; } MATRIX;

/* placed scenery object (0x18 bytes); list ends with model < 0 */
typedef struct { short model; short pad; long x; long y; long z; long arg; short rot; short pad2; } Obj;

extern unsigned long D_801D82D8[];   /* visible-cell bitmask, one word per grid row (32x32 cells of 2048) */
extern MATRIX D_801E91F0;            /* camera matrix */
extern long D_80173318;
extern unsigned long D_1F800000;     /* scratchpad: current primitive packet pointer */

void func_8003A1BC(void);
void func_8003A1AC(int);
void func_800185F0(MATRIX *m, int rot);
void func_80042E08(MATRIX *a, MATRIX *b);
void func_800129AC(void *a, long *pos, MATRIX *m);
unsigned long func_8003486C(unsigned long p, void *env, int n, long arg);
unsigned long func_80034EFC(unsigned long p, void *env, int n, long arg);
#endif
