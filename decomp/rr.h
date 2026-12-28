/* rr.h -- declarations shared by the matching decompilations (Psy-Q types
 * and library calls, the game's globals as found so far). Only what the
 * compiler needs to produce the original code; names marked (?) are guesses.
 *
 * The same files also compile on the PC (RR_HOST, C++; src/decomp_host):
 * there the PSX-only spellings below are replaced by rr_host.h -- 32-bit
 * Psy-Q integer types and the scratchpad's primitive cursor, a guest
 * pointer. What the original compiler sees is unchanged. */
#ifndef RR_H
#define RR_H

#ifdef RR_HOST
#include "rr_host.h"
#else
typedef unsigned char  u_char;
typedef unsigned short u_short;
typedef unsigned int   u_int;
typedef unsigned long  u_long;
#endif
#include "guest.h"   /* GADDR / GUEST / GPTR / GSTR */

/* ---- Psy-Q libgpu (prim.c) ------------------------------------------- */
typedef struct { short x, y, w, h; } RECT;

typedef struct {                 /* flat quad, 0x18 bytes */
    u_long tag;
    u_char r0, g0, b0, code;
    short  x0, y0, x1, y1, x2, y2, x3, y3;
} POLY_F4;

typedef struct {                 /* free-size sprite, 0x14 bytes */
    u_long tag;
    u_char r0, g0, b0, code;
    short  x0, y0;
    u_char u0, v0;
    u_short clut;
    short  w, h;
} SPRT;

typedef struct {                 /* draw-mode packet, 0x0C bytes */
    u_long tag;
    u_long code[2];
} DR_MODE;

void    AddPrim(void *ot, void *p);
u_short GetTPage(int tp, int abr, int x, int y);
void    SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
void    SetPolyF4(POLY_F4 *p);
void    SetSprt(SPRT *p);
void    SetShadeTex(void *p, int tge);
int     sprintf(char *buf, const char *fmt, ...);

/* ---- Psy-Q libgte ------------------------------------------------------ */
typedef struct { short m[3][3]; long t[3]; } MATRIX;          /* 0x20 bytes, 4096 = 1.0 */
typedef struct { long vx, vy, vz, pad; } VECTOR;
typedef struct { short vx, vy, vz, pad; } SVECTOR;

/* ---- Psy-Q libcd ------------------------------------------------------- */
typedef struct { u_char minute, second, sector, track; } CdlLOC;
typedef struct { CdlLOC pos; u_long size; char name[16]; } CdlFILE;

/* ---- scratchpad -------------------------------------------------------- */
#ifndef RR_HOST
#define PRIM_CURSOR (*(void **)0x1F800000)   /* next free primitive */
#endif

/* ---- game globals ------------------------------------------------------ */
/* The frame's double-buffer block (?): D_8012CF68 points at it. Offsets
 * seen so far: the ordering table (0xB68 / 0xB6C are its HUD entries) and
 * prebuilt HUD primitives at 0x22B70 (0x20 bytes) and 0x22B90 (SPRT x5). */
typedef struct {
    u_long  ot[0x22B70 / 4];      /* +0x0000, HUD entries at [0x2DA] / [0x2DB] (?) */
    char    hud_mode[0x20];       /* +0x22B70 (?) */
    SPRT    hud_sprt[5];          /* +0x22B90 (?) */
} DBuf;
extern DBuf   *D_8012CF68;
#define DB     D_8012CF68
extern int     D_8012D088;        /* course variant (mirrored)  */
extern short   D_8007C210;        /* laps setting (?)           */
extern RECT    D_80077128;        /* draw-mode clip (?)         */

/* ---- game routines (not yet decompiled) -------------------------------- */
void  hud_draw_sprite(int x, int y, int digit, int colour);
void *hud_add_digit8(void *p, int x, int y, int digit, int colour);
void  hud_time(int x, int y, int time, int colour, int scale);
void  hud_label(int x, int y, char *text, int colour);
void *hud_add_sprite(void *ot, void *p, int x, int y, int w, int h, int u, int v, int colour);
void *hud_add_sprite_flip(void *ot, void *p, int x, int y, int w, int h, int u, int v, int colour, int tpage);
void *text_draw_big(void *ot, void *p, int x, int y, char *text);
int   rsin(int angle);   /* rsin (?) */
int   rcos(int angle);   /* rcos (?) */

#endif
