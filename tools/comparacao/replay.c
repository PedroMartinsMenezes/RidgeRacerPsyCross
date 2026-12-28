/* Compilado no port com -DRR_COMPARE=ON: parte do estado capturado no
 * RidgeRacerRecomp (captura.h), aperta os mesmos botoes e compara a RAM.
 *   RR_REPLAY=c.cap  RR_SHOTS=N (BMP a cada N quadros)  RR_DUMP=,A,B, (RAM)
 *   RR_MEM="ini-fim:endereco:valor:bytes,..." (linhas mem do replay) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

void input_update(void); int LoadImage(void *r, void *p); int DrawSync(int); void SetDispMask(int);
void psx_srand(unsigned); void CTC2(unsigned value, int reg);

#define SEED 0x8548		/* a semente do rand na RAM (OpenBIOS) */
#define LO   0x80059200u	/* os dados do jogo */
#define HI   0x801F0000u

static struct { u32 mf; u8 pad[8]; u32 h[8192]; } rec;
static FILE *f;
static int n = -1, first[8192], count[8192], worst;
static u32 prev_mf;

static u32 hash(const u32 *w)
{
	u32 x = 2166136261u;
	int i;
	for (i = 0; i < 64; i++) { x = (x ^ w[i]) * 16777619u; x ^= x >> 15; }
	return x;
}

static void start(const char *path)
{
	static u8 ram[RAM_SIZE], spad[1024], vram[0x100000];
	short r[4] = { 0, 0, 1024, 512 };
	char name[600], magic[4];
	u32 c[32];
	FILE *g;
	int i;

	f = fopen(path, "rb");
	if (!f || fread(magic, 4, 1, f) != 1 || memcmp(magic, "RRCP", 4) || fread(ram, sizeof ram, 1, f) != 1
		|| fread(spad, sizeof spad, 1, f) != 1 || fread(vram, sizeof vram, 1, f) != 1)
		rr_fatal("Captura invalida: %s", path);
	memcpy((void *)LO, ram + (LO - RAM_BASE), HI - LO);
	memcpy((void *)SPAD_BASE, spad, sizeof spad);
	LoadImage(r, vram);
	DrawSync(0);
	SetDispMask(1);
	psx_srand(*(u32 *)(ram + SEED));
	snprintf(name, sizeof name, "%s.gte", path);
	g = fopen(name, "rb");
	if (!g || fread(c, sizeof c, 1, g) != 1) rr_fatal("Falta %s", name);
	fclose(g);
	for (i = 0; i < 32; i++) CTC2(c[i], i);
	g_opt.shot_every = getenv("RR_SHOTS") ? atoi(getenv("RR_SHOTS")) : 0;
	g_opt.frames = 1 << 30;
}

static void finish(void)
{
	int b;
	rr_log("REPLAY fim: %d quadros, movie %u, pior %d blocos\n", n + 1, rec.mf, worst);
	for (b = 0; b < 8192; b++)
		if (count[b]) rr_log("BLOCO %08X primeiro %d vezes %d\n", RAM_BASE + b * 256, first[b], count[b]);
	exit(0);
}

static void mem_lines(void)
{
	const char *k = getenv("RR_MEM");
	while (k && *k) {
		u32 a, z, addr, v;
		int bytes;
		if (sscanf(k, "%u-%u:%x:%x:%d", &a, &z, &addr, &v, &bytes) == 5 && rec.mf >= a && prev_mf < z + (n == 0))
			memcpy((void *)addr, &v, bytes);
		if ((k = strchr(k, ','))) k++;
	}
}

void rr_input_update(void)
{
	const char *path = getenv("RR_REPLAY"), *dump = getenv("RR_DUMP");
	char key[16];
	int b, bad = 0;

	if (!path) { input_update(); return; }
	if (n < 0) start(path);
	if (fread(&rec, sizeof rec, 1, f) != 1) finish();
	n++;
	mem_lines();
	prev_mf = rec.mf;
	memcpy((void *)0x80173170, rec.pad, 8);
	for (b = (LO - RAM_BASE) / 256 + 1; b < (HI - RAM_BASE) / 256; b++)
		if (hash((u32 *)(RAM_BASE + b * 256)) != rec.h[b]) {
			if (!count[b]++) first[b] = n;
			bad++;
		}
	if (bad > worst) worst = bad;
	snprintf(key, sizeof key, ",%d,", n);
	if (dump && strstr(dump, key)) {
		char name[64];
		FILE *o;
		snprintf(name, sizeof name, "%06d.ram", n);
		if ((o = fopen(name, "wb"))) {
			fwrite((void *)RAM_BASE, 1, RAM_SIZE, o);
			fwrite((void *)SPAD_BASE, 1, 1024, o);
			fclose(o);
		}
	}
	g_frame = n + 1;	/* o quadro desenhado agora e' o que o Recomp tem na VRAM no proximo */
	input_update();
}
