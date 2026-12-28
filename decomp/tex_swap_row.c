/* 0x80037850: Scenery texture banks: (bank << 8 | row) swaps VRAM row y = 256 + row, x 640..1023 (RECT at 0x8007728C) with that row of a RAM bank (0x801734E0 / 0x801A34E0, 0x300 bytes per row): StoreImage, LoadImage, copy back; row states in D_801D7C10 / D_801D7D10 */
/* From rr-decomp src/fn/func_80037850.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern RECT D_8007728C;             /* one VRAM row from y 256 */
extern u8   D_801D7C10[2][0x100];   /* the bank each RAM copy holds, per row */
extern u32  D_801734E0[][0xC0];     /* RAM copy 1 */
extern u32  D_801A34E0[][0xC0];     /* RAM copy 2 */
void StoreImage(RECT *r, void *p);
void LoadImage(RECT *r, void *p);
void DrawSync(s32 mode);

/* swaps row k & 0xFF to bank k >> 8: VRAM and the RAM copy holding it trade places */
void tex_swap_row(s32 k) {
    u32 buf[0xC0];
    s32 i = k & 0xFF;
    s32 nv, j, t, o;
    u32 *p, *s;
    D_8007728C.y = i + 0x100;
    k >>= 8;
    nv = 3 - D_801D7C10[0][i] - D_801D7C10[1][i];
    if (D_801D7C10[0][i] == k) {
        StoreImage(&D_8007728C, buf); DrawSync(0); LoadImage(&D_8007728C, D_801734E0[i]); DrawSync(0); p = D_801734E0[i];
        for (s = buf, j = 0; j < 0xC0; j++) *p++ = *s++;
        D_801D7C10[0][i] = nv;
    } else if (D_801D7C10[1][i] == k) {
        StoreImage(&D_8007728C, buf); DrawSync(0); LoadImage(&D_8007728C, D_801A34E0[i]); DrawSync(0); p = D_801A34E0[i];
        for (s = buf, j = 0; j < 0xC0; j++) *p++ = *s++;
        D_801D7C10[1][i] = nv;
    }
}
