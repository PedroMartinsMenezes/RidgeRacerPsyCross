/* Incluido a forca (/FI) antes de cada arquivo de decomp/, que fica identico ao
 * original. Faz duas coisas:
 *
 * 1. Define as grafias de decomp/guest.h para o PC. Em x86 com a RAM do PS1 em
 *    0x80000000 os ponteiros do jogo valem como estao; so mudam os casos que
 *    dependiam de registradores do MIPS.
 * 2. Renomeia as chamadas de sistema que o port implementa, para nao colidir
 *    com a biblioteca C nem com as versoes incompletas do PsyCross. */
#ifndef RR_PSX_PREFIX_H
#define RR_PSX_PREFIX_H

#define GUEST_H		/* substitui decomp/guest.h */
#define GADDR(T, a)          ((T)(a))
#define GUEST(p)             ((unsigned long)(p))
#define GPTR(T)              T *
#define GSTR(a, s)           (s)
#define GFN(T)               T
#define GCALL(f)             (f)
#define V0_RETURN(x)         return (x)
#define HOST_INIT(v)         = (v)
#define HOST_INIT_SAVED(off) = 0
#define PTR_POSTINC(T, p)    (((T *)(p))++)

/* video e tempo (src/video.c) */
#define VSync         rr_VSync
#define DrawOTag      rr_DrawOTag
#define ResetGraph    rr_ResetGraph

/* disco (src/disc.c) */
#define CdInit        rr_CdInit
#define CdControl     rr_CdControl
#define CdControlB    rr_CdControl
#define CdControlF    rr_CdControlF
#define CdSync        rr_CdSync
#define CdReady       rr_CdReady
#define CdRead        rr_CdRead
#define CdReadSync    rr_CdReadSync
#define CdSearchFile  rr_CdSearchFile
#define CdGetToc2     rr_CdGetToc2
#define CdMix         rr_CdMix

/* controle, memory card e sistema (src/system.c) */
#define InitPAD       rr_InitPAD
#define StartPAD      rr_StartPAD
#define InitCARD      rr_InitCARD
#define StartCARD     rr_StartCARD
#define _bu_init      rr_bu_init
#define SetMem        rr_SetMem
#define SetGraphDebug rr_SetGraphDebug
#define __main        rr_main
#define ExitCriticalSection rr_ExitCriticalSection
#define open          rr_open
#define close         rr_close
#define read          rr_read
#define write         rr_write
#define rename        rr_rename
#define format        rr_format
#define firstfile     rr_firstfile
#define nextfile      rr_nextfile
#define rand          psx_rand		/* PsyCross: o gerador da BIOS */
#define exit          rr_exit

/* existem no PsyCross, mas diferem das do SDK do jogo (--selftest): valem as
 * originais (src/bridge.inc) */
#define RotMatrix     rr_RotMatrix
#define ScaleMatrix   rr_ScaleMatrix
#define MulMatrix2    rr_MulMatrix2
#define rsin          rr_rsin
#define rcos          rr_rcos
#define InitGeom      rr_InitGeom
#define SetDrawMode   rr_SetDrawMode

/* som: tambem informa o PsyCross (src/spu.c) */
#define SsUtSetReverbType rr_SsUtSetReverbType

#endif
