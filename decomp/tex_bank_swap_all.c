/* 0x8003757C: Scenery texture banks: (bank) each of the 256 VRAM rows from y 256 (rect D_8007727C) exists in three versions: one in VRAM and two in RAM (D_801734E0 and D_801A34E0, 0x300 bytes a row), D_801D7C10 / D_801D7D10 telling which bank each RAM copy holds (VRAM = 3 - a - b); where a RAM copy holds the wanted bank it is swapped with the VRAM row (StoreImage the row, LoadImage the copy, the old row into the buffer) */
/* From rr-decomp src/fn/func_8003757C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern RECT D_8007727C;             /* one VRAM row from y 256 */
extern u8   D_801D7C10[2][0x100];   /* the bank each RAM copy holds, per row */
extern u32  D_801734E0[][0xC0];     /* RAM copy 1 */
extern u32  D_801A34E0[][0xC0];     /* RAM copy 2 */
void StoreImage(RECT *r, void *p);
void LoadImage(RECT *r, void *p);
void DrawSync(s32 mode);

/* every row to bank k at once: VRAM and the RAM copy holding it trade places */
void tex_bank_swap_all(s32 k) {
    u32 buf[0xC0];
    s32 i, nv, j, t;
    u32 *p, *s;
    for (i = 0; i < 0x100; i++) {
        D_8007727C.y = i + 0x100;
        nv = 3 - D_801D7C10[0][i] - D_801D7C10[1][i];
        if (D_801D7C10[0][i] == k) {
            StoreImage(&D_8007727C, buf);
            DrawSync(0);
            LoadImage(&D_8007727C, D_801734E0[i]);
            DrawSync(0);
            p = D_801734E0[i];
            for (s = buf, j = 0; j < 0xC0; j++) *p++ = *s++;
            D_801D7C10[0][i] = nv;
        } else if (D_801D7C10[1][i] == k) {
            StoreImage(&D_8007727C, buf);
            DrawSync(0);
            LoadImage(&D_8007727C, D_801A34E0[i]);
            DrawSync(0);
            p = D_801A34E0[i];
            for (s = buf, j = 0; j < 0xC0; j++) *p++ = *s++;
            D_801D7C10[1][i] = nv;
        }
    }
}
