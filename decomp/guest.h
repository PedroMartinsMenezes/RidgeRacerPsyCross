/* guest.h -- spellings for guest memory that compile the same on both sides.
 *
 * On the PlayStation (the original compiler, what match.py checks) each one
 * is the plain C it stands for, so the machine code is unchanged. On the PC
 * (RR_HOST, src/decomp_host) pointers in the C are host pointers into the
 * emulated RAM / scratchpad, so the places where the game's C deals with
 * guest addresses as numbers need a conversion:
 *
 *   GADDR(T, a)   the guest address a (an integer: a literal like the
 *                 scratchpad's 0x1F800020, or a value read from memory) as
 *                 the pointer type T.            PSX: ((T)(a))
 *   GUEST(p)      the pointer p as its guest address (an unsigned long).
 *                                                PSX: ((unsigned long)(p))
 *   GPTR(T)       a pointer to T stored in guest memory (a struct member, an
 *                 element of a table): 4 bytes holding a guest address.
 *                 Reads give a T *, assignments take one.   PSX: T *
 *                 One name per declaration: `GPTR(T) a, b;` is `T *a, b;`.
 *   GFN(T)        a function pointer of type T (a typedef) stored in guest
 *                 memory: a guest code address.          PSX: T
 *   GCALL(f)      calls through such a pointer: GCALL(tbl[i])(args...).
 *                 On the PC an rr::call to that address from the original's
 *                 jalr (gen_host.py: RR_JALR_PC).          PSX: (f)
 *   GSTR(a, s)    the string literal s, which the original keeps in .rodata
 *                 at the address a: on the PC that copy is handed to game
 *                 code (host memory has no guest address); its contents are
 *                 checked against s at each use.           PSX: (s)
 *   V0_RETURN(x)  a `return;` the original wrote in a function returning a
 *                 value (or its end, reached without a return): the caller
 *                 gets whatever $v0 held there, which on that path is x (read
 *                 off the original's code). On the PC it returns x.
 *                                                PSX: return
 *   HOST_INIT_SAVED(off)  the same for a local the original keeps in a callee-
 *                 saved register that one path reads unset (game_race_loop's
 *                 y in $s4): there it holds the caller's register, which the
 *                 prologue saved at $sp + off; the PC reads that word.
 *                                                PSX: nothing
 *   PTR_POSTINC(T, p)  GCC's lvalue cast `((T *)p)++` (p advanced by one T,
 *                 the old value as a T *): not C++.  PSX: (((T *)(p))++)
 *   HOST_INIT(v)  `TYPE x HOST_INIT(v);`: a local the original reads before
 *                 setting it, where the value cancels out (rival_grid_place's
 *                 w): set to v on the PC (no uninitialised read there).
 *                                                PSX: nothing
 */
#ifndef GUEST_H
#define GUEST_H

#ifdef RR_HOST
#define GADDR(T, a)  (static_cast<T>(rr::hptr((rr::u32)(a))))
#define GUEST(p)     ((unsigned long)rr::gaddr(p))
#define GPTR(T)      rr::GP<T>
#define GSTR(a, s)   (rr::gstr((a), (s)))
#define GFN(T)       rr::u32
#define GCALL(f)     (rr::Jalr((f), RR_JALR_PC))
#define V0_RETURN(x) return (x)
#define HOST_INIT(v) = (v)
#define HOST_INIT_SAVED(off) = (rr::frame_local<int>(off))
#define PTR_POSTINC(T, p) (rr::postinc<T>(p))
#else
#define GADDR(T, a)  ((T)(a))
#define GUEST(p)     ((unsigned long)(p))
#define GPTR(T)      T *
#define GSTR(a, s)   (s)
#define GFN(T)       T
#define GCALL(f)     (f)
#define V0_RETURN(x) return
#define HOST_INIT(v)
#define HOST_INIT_SAVED(off)
#define PTR_POSTINC(T, p) (((T *)(p))++)
#endif

#endif
