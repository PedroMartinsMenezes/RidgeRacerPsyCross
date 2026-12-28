/* O disco: imagem .cue com uma faixa por arquivo. Faixa 1: dados (ISO 9660 em
 * setores de 2352 bytes); as outras: musica, tocada por um dispositivo de audio
 * da SDL. No lugar da libcd, que no PsyCross nao toca faixas de audio. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include "port.h"

#define SECTOR 2352

typedef struct { FILE *f; int start, index1, sectors; } Track;	/* start: LBA do inicio do arquivo */
static Track tracks[100];
static int ntracks, total;

typedef struct { u8 minute, second, sector, track; } CdlLOC;
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;

static SDL_AudioDeviceID audio;
static int loc;				/* CdlSetloc / CdlSeekP (LBA) */
static int play_track = -1;		/* tocando */
static int play_pos, play_end;		/* em quadros de amostra dentro da faixa */
static int ended;			/* a faixa acabou: CdReady devolve CdlDataEnd */
static u8 mix[4] = { 128, 0, 128, 0 };	/* E->E, E->D, D->D, D->E */

static u8 bcd(int v) { return (u8)(v / 10 * 16 + v % 10); }
static int unbcd(u8 v) { return (v >> 4) * 10 + (v & 15); }
static int loc_to_lba(const CdlLOC *l) { return (unbcd(l->minute) * 60 + unbcd(l->second)) * 75 + unbcd(l->sector) - 150; }
static void lba_to_loc(int lba, CdlLOC *l)
{
	lba += 150;
	l->minute = bcd(lba / 4500); l->second = bcd(lba / 75 % 60); l->sector = bcd(lba % 75);
}

void disc_open(const char *cue)
{
	char line[1024], path[2048], dir[1024];
	char *slash;
	FILE *f = fopen(cue, "r");
	int m, s, fr, idx;

	if (!f) rr_fatal("Nao foi possivel abrir o disco:\n%s", cue);
	snprintf(dir, sizeof dir, "%s", cue);
	slash = strrchr(dir, '\\');
	if (strrchr(dir, '/') > slash) slash = strrchr(dir, '/');
	if (slash) slash[1] = 0; else dir[0] = 0;
	while (fgets(line, sizeof line, f)) {
		char *q = strchr(line, '"'), *e = q ? strrchr(line, '"') : 0;
		if (strstr(line, "FILE") && q && e > q) {
			Track *t = &tracks[++ntracks];
			if (ntracks > 98) rr_fatal("Faixas demais no .cue");
			*e = 0;
			snprintf(path, sizeof path, "%s%s", dir, q + 1);
			t->f = fopen(path, "rb");
			if (!t->f) rr_fatal("Falta um arquivo do disco:\n%s", path);
			fseek(t->f, 0, SEEK_END);
			t->sectors = ftell(t->f) / SECTOR;
			t->start = total;
			total += t->sectors;
		} else if (ntracks && sscanf(line, " INDEX %d %d:%d:%d", &idx, &m, &s, &fr) == 4 && idx == 1)
			tracks[ntracks].index1 = (m * 60 + s) * 75 + fr;
	}
	fclose(f);
	if (!ntracks) rr_fatal("O .cue nao tem faixas:\n%s", cue);
}

static int read_data(int lba, int n, u8 *out)
{
	int i;
	for (i = 0; i < n; i++, out += 2048)
		if (lba + i < 0 || lba + i >= tracks[1].sectors
			|| fseek(tracks[1].f, (lba + i) * SECTOR + 24, SEEK_SET) || fread(out, 2048, 1, tracks[1].f) != 1)
			return 0;
	return 1;
}

/* todos os arquivos do jogo estao na raiz */
static int find(const char *name, u32 *lba, u32 *size)
{
	u8 sec[2048];
	u32 dir, len, o, s;
	while (*name == '\\' || *name == '/') name++;
	if (!read_data(16, 1, sec) || memcmp(sec + 1, "CD001", 5)) rr_fatal("A faixa 1 nao e' um disco ISO 9660.");
	dir = *(u32 *)(sec + 156 + 2);
	len = *(u32 *)(sec + 156 + 10);
	for (s = 0; s < (len + 2047) / 2048; s++) {
		if (!read_data(dir + s, 1, sec)) return 0;
		for (o = 0; o < 2048 && sec[o]; o += sec[o]) {
			u32 n = sec[o + 32], want = (u32)strcspn(name, ";"), have = n;
			char *semi = memchr(sec + o + 33, ';', n);
			if (semi) have = (u32)(semi - (char *)(sec + o + 33));
			if (have == want && !_strnicmp(name, (char *)sec + o + 33, want)) {
				*lba = *(u32 *)(sec + o + 2);
				*size = *(u32 *)(sec + o + 10);
				return 1;
			}
		}
	}
	return 0;
}

u8 *disc_read_file(const char *name, u32 *size)
{
	u32 lba;
	u8 *p;
	if (!find(name, &lba, size)) rr_fatal("%s nao esta no disco.", name);
	p = malloc((*size + 2047) & ~2047);
	if (!p || !read_data(lba, (*size + 2047) / 2048, p)) rr_fatal("Erro lendo %s.", name);
	return p;
}

/* ---- musica --------------------------------------------------------------- */

static void SDLCALL audio_callback(void *user, Uint8 *stream, int len)
{
	s16 *out = (s16 *)stream;
	int want = len / 4, got = 0, i;
	if (play_track > 0) {
		int left = play_end - play_pos;
		got = want < left ? want : left;
		fseek(tracks[play_track].f, play_pos * 4, SEEK_SET);
		got = (int)fread(out, 4, got, tracks[play_track].f);
		play_pos += got;
		if (got < want) { play_track = -1; ended = 1; }
		for (i = 0; i < got; i++) {
			int l = out[i * 2], r = out[i * 2 + 1];
			int nl = (l * mix[0] + r * mix[3]) >> 7, nr = (r * mix[2] + l * mix[1]) >> 7;
			out[i * 2] = nl > 32767 ? 32767 : nl < -32768 ? -32768 : nl;
			out[i * 2 + 1] = nr > 32767 ? 32767 : nr < -32768 ? -32768 : nr;
		}
	}
	memset(out + got * 2, 0, (want - got) * 4);
}

void disc_audio_init(void)
{
	SDL_AudioSpec want = { 0 };
	if (g_opt.mute || SDL_InitSubSystem(SDL_INIT_AUDIO)) return;
	want.freq = 44100; want.format = AUDIO_S16LSB; want.channels = 2; want.samples = 1024;
	want.callback = audio_callback;
	audio = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
	if (audio) SDL_PauseAudioDevice(audio, 0);
	else rr_log("sem audio de CD: %s\n", SDL_GetError());
}

static void play(int lba)
{
	int t;
	for (t = ntracks; t > 1 && lba < tracks[t].start; t--) ;
	if (t < 2) return;			/* a faixa 1 nao e' musica */
	play_pos = (lba - tracks[t].start) * (SECTOR / 4);
	play_end = tracks[t].sectors * (SECTOR / 4);
	ended = 0;
	play_track = t;
	rr_log("cd: faixa %d\n", t);
}

/* ---- libcd ---------------------------------------------------------------- */

int rr_CdInit(void) { return 1; }

int rr_CdControl(int com, u8 *param, u8 *result)
{
	com &= 0xFF;
	if (audio) SDL_LockAudioDevice(audio);
	switch (com) {
	case 0x02: case 0x15: case 0x16:	/* Setloc, SeekL, SeekP */
		if (param) loc = loc_to_lba((CdlLOC *)param);
		if (com != 0x02) play_track = -1;
		break;
	case 0x03: play(loc); break;
	case 0x08: case 0x09:			/* Stop, Pause: Play retoma daqui */
		if (play_track > 0) loc = tracks[play_track].start + play_pos / (SECTOR / 4);
		play_track = -1;
		break;
	case 0x0E: break;			/* Setmode */
	default: rr_log("cd: comando %02X ignorado\n", com);
	}
	if (audio) SDL_UnlockAudioDevice(audio);
	if (result) memset(result, 0, 8), result[0] = play_track > 0 ? 0x82 : 0x02;
	return 1;
}

int rr_CdControlF(int com, u8 *param) { return rr_CdControl(com, param, 0); }

int rr_CdSync(int mode, u8 *result)
{
	if (result) result[0] = play_track > 0 ? 0x82 : 0x02;
	return 2;				/* CdlComplete */
}

int rr_CdReady(int mode, u8 *result)
{
	if (result) memset(result, 0, 8), result[0] = play_track > 0 ? 0x82 : 0x02;
	if (ended) { ended = 0; return 4; }	/* CdlDataEnd */
	return play_track > 0 ? 1 : 0;		/* CdlDataReady: o relatorio de posicao */
}

static int read_ok = 1;
int rr_CdRead(int sectors, void *buf, int mode) { read_ok = read_data(loc, sectors, buf); return read_ok; }
int rr_CdReadSync(int mode, u8 *result) { return read_ok ? 0 : -1; }

CdlFILE *rr_CdSearchFile(CdlFILE *fp, char *name)
{
	u32 lba, size;
	if (!find(name, &lba, &size)) { rr_log("cd: %s nao encontrado\n", name); return 0; }
	lba_to_loc(lba, &fp->pos);
	fp->pos.track = 0;
	fp->size = size;			/* o nome nao: disc_load_game_files reserva so 12 bytes */
	return fp;
}

int rr_CdGetToc2(int session, CdlLOC *toc)
{
	int i;
	lba_to_loc(total, &toc[0]); toc[0].track = 0;
	for (i = 1; i <= ntracks; i++) { lba_to_loc(tracks[i].start + tracks[i].index1, &toc[i]); toc[i].track = bcd(i); }
	return ntracks;
}

int rr_CdMix(u8 *vol) { memcpy(mix, vol, 4); return 1; }
