/* common.h -- the integer types of rr-decomp's C (src/fn), imported with
 * those functions. From rr-decomp, MIT License, Copyright (c) 2026
 * kazuyette (decomp/LICENSE.rr-decomp). On the PC (RR_HOST) rr_host.h comes
 * first; the PlayStation sizes hold there too (long = 32 bits on MSVC). */
#ifndef COMMON_H
#define COMMON_H
#ifdef RR_HOST
#include "rr_host.h"
#include "guest.h"   /* GADDR / GUEST / GPTR / GSTR (not from rr-decomp) */
#endif
typedef signed char s8; typedef unsigned char u8;
typedef short s16; typedef unsigned short u16;
typedef long s32; typedef unsigned long u32;
typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "guest.h"   /* GADDR / GUEST / GPTR / GSTR (not from rr-decomp) */
#endif
