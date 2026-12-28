/* 0x80031238: Memory card: a save header: magic 'SC', icon flag 0x11, 1 block, the title (sprintf), and the icon's palette and pixels read back from VRAM (StoreImage) */
/* From rr-decomp src/fn/func_80031238.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern RECT D_800775C4;
extern char D_8007724C[];   /* the title format */
void StoreImage(RECT *r, void *p);
void DrawSync(s32 mode);

/* a memory card file header: "SC", icon flags, title, the CLUT and the icon read back from VRAM */
void card_header_make(u8 *buf, char *title, s32 clut, s32 x, s32 y) {
    s32 i;
    buf[0] = 'S';
    buf[1] = 'C';
    buf[2] = 0x11;
    buf[3] = 1;
    sprintf((char *)buf + 4, D_8007724C, title);
    D_800775C4.x = (clut & 0xF) << 4;
    D_800775C4.y = clut / 16 + 0x1E0;
    D_800775C4.w = 16;
    D_800775C4.h = 1;
    StoreImage(&D_800775C4, buf + 0x60);
    DrawSync(0);
    for (i = 0; i < 1; i++) {
        D_800775C4.x = x + i * 4;
        D_800775C4.y = y;
        D_800775C4.w = 4;
        D_800775C4.h = 16;
        StoreImage(&D_800775C4, buf + 0x80 + i * 0x80);
        DrawSync(0);
    }
}
