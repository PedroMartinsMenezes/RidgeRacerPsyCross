/* 0x80038018: Objects: one command of the helicopter's keyframe script (0 set position / rotation, 1 move to, ...) */
/* From rr-decomp src/fn/func_80038018.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

/* jtbl: jtbl_80010754 */
typedef struct { s32 x, y, z, w; } V4;
typedef struct {            /* the helicopter's script interpreter */
    GPTR(s16) base;         /* the script */
    GPTR(s16) pc;           /* the next word */
    u16 op;                 /* the move running */
    s16 _a;
    s32 t;                  /* +0x0C: its frame */
    s32 len;                /* +0x10: its length */
    V4  pos0;               /* +0x14: start position */
    V4  from;               /* +0x24 */
    V4  to;                 /* +0x34 */
    V4  rot;                /* +0x44 */
    s32 w54, w58, w5C;      /* turn speeds */
    s32 _60;
    V4  rot_to;             /* +0x64 */
    s32 height;             /* +0x74 */
    s32 w78;
} HeliScript;
extern s16  D_8007C210;     /* the course */
extern s16 *D_80074D94[];   /* the two scripts */
s32 rand(void);

/* one script command: 0 place, 1 fly to (then as 2), 2 wait, 3..5 set an angle, 6..8 turn to one, 9 restart */
void heli_script_step(HeliScript *s) {
    s16 *pc = s->pc;
    u16 op = *pc++;
    s32 t;
    s16 *t2;
    switch ((s16)op) {
    case 0:
        s->pos0.x = (u16)*pc++;
        s->pos0.y = *pc++;
        s->pos0.z = (u16)*pc++;
        s->rot.x = *pc++;
        s->rot.y = *pc++;
        s->rot.z = *pc++;
        s->to = s->pos0;
        s->rot_to = s->rot;
        break;
    case 1:
        s->from = s->to;
        s->to.x = (u16)*pc++;
        s->to.y = *pc++;
        s->to.z = (u16)*pc++;
        s->height = *pc++;
        if (D_8007C210 >= 3) {
            s->height = *pc;
        }
        pc++;
        s->height <<= 8;
    case 2:
        t = *pc++;
        s->t = 0;
        s->op = op;
        s->len = t;
        break;
    case 3:
        s->rot.x = s->rot_to.x = *pc++;
        break;
    case 4:
        s->rot.y = s->rot_to.y = *pc++;
        break;
    case 5:
        s->rot.z = s->rot_to.z = *pc++;
        break;
    case 6:
        s->rot_to.x = *pc++;
        s->w54 = *pc++;
        break;
    case 7:
        s->rot_to.y = *pc++;
        s->w58 = *pc++;
        break;
    case 8:
        s->rot_to.z = *pc++;
        s->w5C = *pc++;
        break;
    case 9:
        t2 = D_80074D94[rand() & 1];
        s->w78 = 0;
        s->base = t2;
        pc = t2;
        break;
    }
    s->pc = pc;
}
