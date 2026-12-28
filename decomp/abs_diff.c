/* 0x80021FA4: Math: |a - b| */
/* From rr-decomp src/fn/func_80021FA4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
s32 abs_diff(s32 a, s32 b) { return b < a ? a - b : b - a; }
