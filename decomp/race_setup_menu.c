/* 0x8001F23C: Menu: the race setup screen (called through a pointer). Up / down pick an item (D_801D77B0), confirm edits it and left / right change: 0 course (D_8007C210), 1 transmission (car +0x80), 2 car (car +2), 3 music (D_801D34E0, 0 = random), 4 start (music fade, picks the track), 5 back; draws with race_setup_draw, menu music by menu_music_update */
/* From rr-decomp src/fn/func_8001F23C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef short s16;
typedef struct { s16 flag, id; u8 p0[0x80 - 4]; s16 h80; } Car;
extern Car D_8007C258;
extern s16 D_8012CF90, D_8007C210, D_801D77B0, D_801E90C0, D_801D7E90, D_801D34E0, D_8007C2D8, D_8007C25A;
extern s16 D_801D77D8, D_801E90A8, D_801E91B0, D_801733B8, D_801E91A0;
typedef struct { u8 st, id; u16 btn; u16 p4; u16 trg; } Pad;
extern Pad D_801D35A8;
extern u16 D_801D77D0, D_80173310, D_8007B1E8, D_801E91A8, D_801D34F8, D_801D7E18;
extern s32 D_8012CD90, D_80173338, D_80173300, D_801E91C0;
void menu_music_update(s32);
void SetDispMask(s32);
void sfx_start(s32);
void cd_music_set_fade(s32);
s32 rand(void);
void race_setup_draw(void);
void menu_background_draw(s32);
void race_setup_menu(void)
{
    Car *p = &D_8007C258;
    s32 old, v, c;
    s16 w;

    if (D_8012CF90 == 0)
        menu_music_update(1);
    if (D_801D77D0 == 0) {
        if (D_8012CF90)
            D_8012CF90++;
        if (D_80173310 < 60)
            D_80173310++;
        if (D_80173310 == 2)
            SetDispMask(1);
        D_8007B1E8++;
    }
    if (D_8012CF90 == 0 && D_801D77D0 == 0) {
        if (D_801E90C0 == 0) {
            old = D_801D77B0;
            if (D_801D35A8.trg & 0x8000) {
                if (D_801D77B0 >= 4) {
                    if (D_801D77B0 >= 5) {
                        D_801D77B0--;
                        D_8007B1E8 = 0;
                    }
                } else if (D_801D77B0 > 0) {
                    D_801D77B0--;
                    D_8007B1E8 = 0;
                }
            }
            if (D_801D35A8.trg & 0x2000) {
                w = D_801D77B0;
                if (w >= 4) c = w < 5; else c = w < 3;
                if (c) {
                    D_801D77B0 = w + 1;
                    D_8007B1E8 = 0;
                }
            }
/*VE*/            if ((D_801D35A8.trg & 0x1000) && D_801D77B0 >= 4) {
                D_8007B1E8 = 0;
                D_801D77B0 = D_801E91A8;
            }
            if ((D_801D35A8.trg & 0x4000) && D_801D77B0 < 4) {
                D_801E91A8 = D_801D77B0;
                D_801D77B0 = D_801D77B0 < 2 ? 4 : 5;
                D_8007B1E8 = 0;
            }
            if (old != D_801D77B0)
                sfx_start(0x1F);
            if (D_801D35A8.trg & 0x860) {
                if (D_801D77B0 < 4) {
                    sfx_start(0x2D);
                    switch (D_801D77B0) {
                    case 0:
                        D_8012CD90 = D_8007C210;
                        break;
                    case 1:
                        D_8012CD90 = D_8007C2D8;
                        break;
                    case 2:
                        D_8012CD90 = D_8007C25A;
                        break;
                    case 3:
                        D_8012CD90 = D_801D34E0;
                        break;
                    }
                    D_801D7E90 = 0;
                    D_801E90C0 = !D_801E90C0;
                } else if (D_801D77B0 == 4) {
                    sfx_start(0x20);
                    v = D_801D34E0;
                    D_8012CF90 = 1;
                    if (v == 0)
                        v = (rand() & 0xFFF) % 6 + 1;
                    D_80173338 = v;
                    cd_music_set_fade(-1);
                } else if (D_801D77B0 == 5) {
                    sfx_start(0x2D);
                    D_801D34F8 = 0x11;
                    D_8007C258.id = (D_8007C258.id + 13) % 13;
                }
            }
            if (D_801D35A8.trg & 0x90) {
                sfx_start(0x24);
                D_801E91A0 = 0;
                D_801D34F8 = 2;
                D_8007C258.id = (D_8007C258.id + 13) % 13;
            }
        } else {
            if (D_801D35A8.trg & 0x8000) {
                D_801D7E90 = -1;
                switch (D_801D77B0) {
                case 0:
                    if (D_8007C210 >= 2) {
                        D_8007C210--;
                        sfx_start(0x21);
                    }
                    break;
                case 1:
                    if (p->h80 == 1) {
                        p->h80 = 0;
                        sfx_start(0x21);
                    }
                    break;
                case 2:
                    if (p->id > -D_801D77D8) {
                        p->id--;
                        sfx_start(0x21);
                    }
                    break;
                case 3:
                    if (D_801D34E0 > 0) {
                        D_801D34E0--;
                        sfx_start(0x21);
                    }
                    break;
                }
            }
            if (D_801D35A8.trg & 0x2000) {
                D_801D7E90 = 1;
                switch (D_801D77B0) {
                case 0:
                    if (D_8007C210 < D_801E90A8) {
                        D_8007C210++;
                        sfx_start(0x2C);
                    }
                    break;
                case 1:
                    if (p->h80 == 0) {
                        p->h80 = 1;
                        sfx_start(0x2C);
                    }
                    break;
                case 2:
                    if (p->id < D_80173300 - 1) {
                        p->id++;
                        sfx_start(0x2C);
                    }
                    break;
                case 3:
                    if (D_801D34E0 < 6) {
                        D_801D34E0++;
                        sfx_start(0x2C);
                    }
                    break;
                }
            }
            if (D_801D35A8.trg & 0x860) {
                sfx_start(0x2D);
                D_801D7E90 = 0;
                D_801E90C0 = !D_801E90C0;
            }
            if (D_801D35A8.trg & 0x90) {
                sfx_start(0x24);
                switch (D_801D77B0) {
                case 0:
                    D_8007C210 = D_8012CD90;
                    break;
                case 1:
                    D_8007C2D8 = D_8012CD90;
                    break;
                case 2:
                    D_8007C25A = D_8012CD90;
                    break;
                case 3:
                    D_801D34E0 = D_8012CD90;
                    break;
                }
                D_801E90C0 = !D_801E90C0;
            }
        }
    }
    if (D_801D77D0 == 0) {
        D_801E91C0 += ((p->id << 16) - D_801E91C0) / 16;
        if ((D_801D35A8.btn & 8) && D_801E91B0 < 64)
            D_801E91B0++;
        if ((D_801D35A8.btn & 4) && D_801E91B0 >= -63)
            D_801E91B0--;
        D_801D7E18 += D_801E91B0;
        if (D_8012CF90 > 90) {
            D_801D34F8 = 0;
            D_8007C258.id = (D_8007C258.id + 13) % 13;
        }
    }
    race_setup_draw();
    menu_background_draw(0xF5);
    if (D_801D34F8 != 7) {
        if (D_8007C210 >= 5) {
            D_801733B8 = 1;
            D_8007C210 -= 4;
        } else
            D_801733B8 = 0;
    }
}
