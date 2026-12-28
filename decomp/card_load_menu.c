/* 0x80032150: Memory card: the load screen: the list of the game's saves (card_load_list_draw), up / down with repeat (menu_key_repeat), confirm loads (card_load_file), messages in a box */
/* From rr-decomp src/fn/func_80032150.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
extern u16 D_80173310, D_801D77D0;
extern u16 D_801D35A8[];
extern s32 D_8007C240, D_8007C4D0, D_80173370;
extern s16 D_801D34F8;
extern char D_80010630[], D_8001063C[];
void menu_music_update(s32);
void SetDispMask(s32);
void sfx_start(s32);
s32 card_load_file(s32);
void menu_key_repeat(void);
void message_box_draw(char *, s32);
void card_cursor_draw(s32);
void card_load_list_draw(void);
void menu_background_draw(s32);
void card_load_menu(void)
{
    s32 old;
    menu_music_update(1);
    if (D_80173310 == 2)
        SetDispMask(1);
    if (D_801D77D0 == 0) {
        D_80173310++;
        if (D_8007C240 == 0) {
            if (D_801D35A8[3] & 0x90) {
                D_801D34F8 = 23;
                sfx_start(0x24);
            }
            if (D_801D35A8[3] & 0x860) {
                if (D_8007C4D0 == 0) {
                    D_801D34F8 = 23;
                    sfx_start(0x24);
                } else {
                    D_8007C240 = card_load_file(D_8007C4D0 - 1) ? 1 : 2;
                    sfx_start(D_8007C240 ? 0x2D : 0x1C);
                }
            }
            if (D_80173370 - 1 < D_8007C4D0)
                D_8007C4D0 = D_80173370 - 1;
            menu_key_repeat();
            old = D_8007C4D0;
            if ((D_801D35A8[3] & 0x1000) && old > 0)
                D_8007C4D0 = old - 1;
            if ((D_801D35A8[3] & 0x4000) && D_8007C4D0 < D_80173370 - 1)
                D_8007C4D0++;
            if ((D_801D35A8[3] & 0x8000) && D_8007C4D0 > 8)
                D_8007C4D0 -= 8;
            if ((D_801D35A8[3] & 0x2000) && D_80173370 >= 10 && D_8007C4D0 > 0 && D_8007C4D0 < 9) {
                D_8007C4D0 += 8;
                if (D_80173370 - 1 < D_8007C4D0)
                    D_8007C4D0 = D_80173370 - 1;
            }
            if (old != D_8007C4D0)
                sfx_start(0x28);
        } else if (D_8007C240 == 1) {
            if (D_801D35A8[3] & 0x8F0) {
                sfx_start(0x28);
                D_8007C240 = 0;
            }
            message_box_draw(D_80010630, 0x7A);
        } else if (D_8007C240 == 2) {
            if (D_801D35A8[3] & 0x8F0) {
                sfx_start(0x28);
                D_8007C240 = 0;
            }
            message_box_draw(D_8001063C, 0x79);
        }
    }
    if (D_8007C240 == 0)
        card_cursor_draw(0);
    card_load_list_draw();
    menu_background_draw(0xF3);
}
