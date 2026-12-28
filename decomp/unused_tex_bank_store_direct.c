/* 0x80037C30: Scenery texture banks (unused): StoreImage of the 256 rows from y 256 into RAM bank n (0x801734E0 + n * 0x30000) */
/* From rr-decomp src/fn/func_80037C30.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { u8 px[0x30000]; } TexBank;   /* one RAM copy of the rows (0x30000 bytes) */
extern RECT    D_80077274;  /* the 256 rows from y 256 */
extern TexBank D_801734E0[];
void StoreImage(RECT *r, void *p);
void DrawSync(s32 mode);

void unused_tex_bank_store_direct(s32 bank) {
    StoreImage(&D_80077274, &D_801734E0[bank]);
    DrawSync(0);
}
