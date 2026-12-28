/* --selftest: as funcoes da libgte / libgpu do PsyCross que o jogo usa, contra o
 * codigo original do PSX.EXE, com entradas aleatorias. Compara o retorno, a
 * memoria escrita e os registradores da GTE. */
#include <stdio.h>
#include <string.h>
#include "port.h"

unsigned MFC2(int reg); unsigned CFC2(int reg); void MTC2(unsigned, int); void CTC2(unsigned, int);

#define FUNCS \
	T(0x80042E08, MulMatrix2, "MM", 1) T(0x800445D4, RotMatrix, "AM", 1) T(0x80043204, TransMatrix, "MV", 1) \
	T(0x80043228, ScaleMatrix, "MV", 1) T(0x80044D0C, rsin, "i", 1) T(0x80044E2C, rcos, "i", 1) \
	T(0x80041148, SquareRoot0, "p", 1) T(0x80043F08, NormalClip, "iii", 1) T(0x80043C80, DpqColor, "BiB", 0) \
	T(0x80043B3C, RotTransPers3, "AAABBBBB", 1) T(0x80043470, SetRotMatrix, "M", 0) T(0x800434A0, SetLightMatrix, "M", 0) \
	T(0x800434D0, SetColorMatrix, "M", 0) T(0x80043500, SetTransMatrix, "M", 0) T(0x80040CB8, InitGeom, "", 0) \
	T(0x8003FC08, SetFarColor, "ccc", 0) T(0x8003FBE8, SetBackColor, "ccc", 0) T(0x8003FC9C, SetGeomOffset, "ss", 0) \
	T(0x8003FCB4, SetGeomScreen, "s", 0) T(0x8004617C, SetDrawMode, "Bbbtz", 0) \
	T(0x80047B98, SetPolyF4, "B", 0) T(0x80047BAC, SetPolyFT4, "B", 0) T(0x80047BC0, SetPolyG4, "B", 0) \
	T(0x80047BD4, SetPolyGT4, "B", 0) T(0x80047C10, SetSprt, "B", 0) T(0x80047BE8, SetSprt8, "B", 0) \
	T(0x80047C60, SetTile, "B", 0) T(0x80047C88, SetLineF2, "B", 0) T(0x80047AF8, SetSemiTrans, "Bb", 0) \
	T(0x80047B20, SetShadeTex, "Bb", 0)

#define T(a, n, s, r) int n();
FUNCS
#undef T
typedef int (*Fn)(u32, u32, u32, u32, u32, u32, u32, u32);
static const struct { u32 addr; int (*fn)(); const char *name, *args; int ret; } tests[] = {
#define T(a, n, s, r) { a, n, #n, s, r },
	FUNCS
#undef T
};

static u32 seed = 0x1234567;
static u32 rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }

typedef struct { u8 mem[8][64]; u32 d[32], c[32]; int ret; } State;

static void gte_set(const u32 *d, const u32 *c)
{
	int i;
	for (i = 0; i < 32; i++) if (i != 15 && i != 28 && i != 29 && i != 31) MTC2(d[i], i);
	for (i = 0; i < 31; i++) CTC2(c[i], i);
}
static void gte_get(State *s)
{
	int i;
	for (i = 0; i < 32; i++) s->d[i] = i == 28 || i == 29 ? 0 : MFC2(i);
	for (i = 0; i < 32; i++) s->c[i] = CFC2(i);
}

/* diferem mesmo: o jogo usa as originais (bridge.inc) */
static int known(const char *n)
{
	static const char *k[] = { "RotMatrix", "ScaleMatrix", "MulMatrix2", "rsin", "rcos", "InitGeom", "SetDrawMode" };
	int i;
	for (i = 0; i < 7; i++) if (!strcmp(n, k[i])) return 1;
	return 0;
}

int selftest(void)
{
	static u8 (*arena)[64] = (void *)0x80100000;	/* os mesmos ponteiros nas duas execucoes */
	int t, k, i, j, bad_total = 0;
	for (t = 0; t < sizeof tests / sizeof *tests; t++) {
		int bad = 0;
		char why[200] = "";
		for (k = 0; k < 2000; k++) {
			static State in, a, b;
			u32 args[8] = { 0 };
			for (i = 0; i < 32; i++) in.d[i] = (s16)rnd(), in.c[i] = (s16)rnd();
			for (i = 0; i < 5; i++) in.c[i] = in.c[8 + i] = in.c[16 + i] = (rnd() & 0x0FFF0FFF);
			in.c[5] = rnd() % 4000; in.c[6] = rnd() % 4000; in.c[7] = 2000 + rnd() % 20000; in.c[26] = 320;
			in.c[24] = 160 << 16; in.c[25] = 120 << 16;
			for (i = 0; i < 8; i++) for (j = 0; j < 64; j += 2) *(s16 *)&in.mem[i][j] = (s16)rnd() >> 4;
			for (i = 0; tests[t].args[i]; i++) {
				u32 r = rnd();
				u32 *w = (u32 *)in.mem[i];
				switch (tests[t].args[i]) {
				case 'M': for (j = 0; j < 9; j++) ((s16 *)w)[j] = (s16)(rnd() % 8193 - 4096);
					  for (j = 5; j < 8; j++) w[j] = (s16)rnd(); args[i] = (u32)arena[i]; break;
				case 'V': for (j = 0; j < 4; j++) w[j] = rnd() % 8193; args[i] = (u32)arena[i]; break;
				case 'A': case 'B': args[i] = (u32)arena[i]; break;
				case 'i': args[i] = (s32)r >> (8 + (k & 7)); break;
				case 'p': args[i] = r >> (1 + (k & 15)); break;
				case 'c': args[i] = r & 0xFF; break;
				case 's': args[i] = r & 0x3FF; break;
				case 'b': args[i] = r & 1; break;
				case 't': args[i] = r & 0x9FF; break;
				case 'z': args[i] = 0; break;
				}
			}
			gte_set(in.d, in.c); memcpy(arena, in.mem, sizeof in.mem);
			a.ret = mips_call(tests[t].addr, args, 8);
			memcpy(a.mem, arena, sizeof a.mem); gte_get(&a);
			gte_set(in.d, in.c); memcpy(arena, in.mem, sizeof in.mem);
			b.ret = ((Fn)tests[t].fn)(args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7]);
			memcpy(b.mem, arena, sizeof b.mem); gte_get(&b);
			if (!tests[t].ret) a.ret = b.ret = 0;
			if (a.ret != b.ret || memcmp(a.mem, b.mem, sizeof a.mem)) {
				if (!bad++) {
					int o = 0;
					while (o < sizeof a.mem && a.mem[0][o] == b.mem[0][o]) o++;
					if (o < sizeof a.mem) sprintf(why, "arg %d byte +%d: original %02X, PsyCross %02X", o / 64, o % 64, a.mem[0][o], b.mem[0][o]);
					else sprintf(why, "retorno: original %d, PsyCross %d (arg %d)", a.ret, b.ret, (int)args[0]);
				}
			} else if (memcmp(a.c, b.c, 31 * 4)) {
				if (!bad++) { for (i = 0; a.c[i] == b.c[i]; i++) ; sprintf(why, "GTE controle %d: original %08X, PsyCross %08X", i, a.c[i], b.c[i]); }
			}
		}
		if (bad && !known(tests[t].name)) bad_total++;
		printf("%-16s %s %s\n", tests[t].name, !bad ? "ok" : known(tests[t].name) ? "difere, usa a original;" : "DIFERE", why);
		if (bad) printf("%-16s   em %d de 2000 casos\n", "", bad);
	}
	printf("%d diferencas novas\n", bad_total);
	return bad_total != 0;
}
