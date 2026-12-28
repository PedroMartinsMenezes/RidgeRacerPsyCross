/* 0x8002E740: Input: InitPAD with the two receive buffers at D_80173170 (0x10 bytes each), StartPAD */
/* From rr-decomp src/fn/func_8002E740.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 data[0x10]; } PadBuf;
extern PadBuf D_80173170[2];   /* receive buffers, port 1 and port 2 (8 bytes apart, 0x10 long) */
void InitPAD(void *buf1, s32 len1, void *buf2, s32 len2);
void StartPAD(void);

void pad_init(void) {
    InitPAD(&D_80173170[0], 0x10, &D_80173170[0].data[8], 0x10);
    StartPAD();
}
