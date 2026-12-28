/* 0x800324F4: Memory card: the save screen: reads the card (card_dir_scan), saves new (card_save_new) or over the chosen one (card_save_over), list card_save_list_draw */
/* From rr-decomp src/fn/func_800324F4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
extern u16 D_80173310, D_801D77D0;
extern u16 D_801D35A8[];
extern s32 D_8007C240, D_8007C4D0, D_80173370;
extern s16 D_801D34F8, D_8012CFD8;
extern char D_80010648[], D_80010654[], D_80010660[], D_80010670[];
void menu_music_update(s32);
void SetDispMask(s32);
void sfx_start(s32);
s32 card_save_new(void);
s32 card_save_over(void);
void card_dir_scan(void);
void menu_key_repeat(void);
void message_box_draw(char *, s32);
void card_cursor_draw(s32);
void card_save_list_draw(void);
void menu_background_draw(s32);
void card_save_menu(void)
{
    s32 old, r;
    menu_music_update(1);
    if (D_80173310 == 2)
        SetDispMask(1);
    if (D_801D77D0 == 0) {
        D_80173310++;
        if (D_8007C240 == 0) {
            if (D_801D35A8[3] & 0x90) {
                sfx_start(0x24);
                D_801D34F8 = 23;
            }
            if (D_801D35A8[3] & 0x860) {
                switch (D_8007C4D0) {
                case 0:
                    sfx_start(0x24);
                    D_801D34F8 = 23;
                    goto skip;
                case 1:
                    r = card_save_new();
                    if (r == -1) {
                        D_8007C240 = 3;
                        sfx_start(0x1C);
                    } else {
                        D_8007C240 = r ? 1 : 2;
                        sfx_start(r ? 0x2D : 0x1C);
                    }
                    break;
                default:
                    r = card_save_over();
                    D_8007C240 = r ? 1 : 2;
                    sfx_start(r ? 0x2D : 0x1C);
                    break;
                }
                card_dir_scan();
                D_80173370 = D_8012CFD8 + 2;
            }
        skip:
            if (D_80173370 - 1 < D_8007C4D0)
                D_8007C4D0 = D_80173370 - 1;
            menu_key_repeat();
            old = D_8007C4D0;
            if ((D_801D35A8[3] & 0x1000) && old > 0)
                D_8007C4D0 = old - 1;
            if ((D_801D35A8[3] & 0x4000) && D_8007C4D0 < D_80173370 - 1)
                D_8007C4D0++;
            if ((D_801D35A8[3] & 0x8000) && D_8007C4D0 >= 10)
                D_8007C4D0 -= 8;
            if ((D_801D35A8[3] & 0x2000) && D_80173370 >= 11 && D_8007C4D0 >= 2 && D_8007C4D0 < 10) {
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
            message_box_draw(D_80010648, 0x7A);
        } else if (D_8007C240 == 2) {
            if (D_801D35A8[3] & 0x8F0) {
                sfx_start(0x28);
                D_8007C240 = 0;
            }
            message_box_draw(D_80010654, 0x7A);
        } else if (D_8007C240 == 3) {
            if (D_801D35A8[3] & 0x8F0) {
                sfx_start(0x28);
                D_8007C240 = 0;
            }
            message_box_draw(D_80010660, 0x79);
        } else {
            if (D_801D35A8[3] & 0x8F0) {
                sfx_start(0x28);
                D_8007C240 = 0;
            }
            message_box_draw(D_80010670, 0x79);
        }
    }
    if (D_8007C240 == 0)
        card_cursor_draw(1);
    card_save_list_draw();
    menu_background_draw(0xF3);
}
