/* 0x80039FD4: CD-DA music, each frame (main loop @80012458): D_80173428 == 1 reads the TOC (func_80054264 -> D_801D3500, 4 bytes per track: min, sec, sector, track; count D_801D9048), starts every audio track 10 sectors earlier (toc_from_bcd / toc_to_bcd); else runs state D_800772A0 (0 play tick, 1 stop, 2 pause, 3 request play), then CdSync(1, 0) */
/* From rr-decomp src/fn/func_80039FD4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 minute, second, sector, track; } CdlLOC;
extern u8     D_80173428;   /* 1: the TOC is still to be read */
extern u8     D_800772A0;   /* the state */
extern CdlLOC D_801D3500[]; /* the TOC */
extern s16    D_801D9048;   /* number of tracks */
s32  CdGetToc2(s32 sess, CdlLOC *toc);
void toc_from_bcd(void);
void toc_to_bcd(void);
void cd_music_play_tick(void);
void cd_music_stop(void);
void cd_music_pause(void);
void cd_music_request_play(void);
s32  CdSync(s32 mode, u8 *result);

/* the CD music, once a frame: first the TOC (every track start 10 sectors earlier), then the state's step */
void cd_music_update(void) {
    s32 unused[2];
    s32 i, f;
    if (D_80173428 == 1) {
        D_801D9048 = CdGetToc2(1, D_801D3500);
        toc_from_bcd();
        for (i = 2; i <= D_801D9048; i++) {
            f = D_801D3500[i].sector;
            f -= 10;
            if (f < 0) {
                if (D_801D3500[i].second == 0) {
                    D_801D3500[i].minute--;
                    D_801D3500[i].second = 59;
                } else {
                    D_801D3500[i].second--;
                }
                f += 75;
            }
            D_801D3500[i].sector = f;
        }
        toc_to_bcd();
        D_80173428 = 0;
    } else {
        switch (D_800772A0) {
        case 0: cd_music_play_tick(); break;
        case 1: cd_music_stop(); break;
        case 2: cd_music_pause(); break;
        case 3: cd_music_request_play(); break;
        }
        CdSync(1, 0);
    }
}
