/* Controle, memory card e o resto do sistema. O memory card e' a pasta saves/:
 * "bu00:NOME" vira saves/NOME. */
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include "port.h"

void PadInitDirect(u8 *, u8 *); void PadStartCom(void); void PsyX_UpdateInput(void);

/* sem efeito no PC */
int rr_InitCARD(void) { return 0; }
int rr_StartCARD(void) { return 0; }
int rr_bu_init(void) { return 0; }
int rr_SetMem(void) { return 0; }
int rr_SetGraphDebug(void) { return 0; }
int rr_main(void) { return 0; }
int rr_ExitCriticalSection(void) { return 0; }

void rr_log(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt); vfprintf(stdout, fmt, ap); va_end(ap);
	fflush(stdout);
}

void rr_fatal(const char *fmt, ...)
{
	char msg[2048];
	va_list ap;
	va_start(ap, fmt); vsnprintf(msg, sizeof msg, fmt, ap); va_end(ap);
	rr_log("ERRO: %s\n", msg);
	if (!g_opt.frames && !g_opt.headless) MessageBoxA(NULL, msg, "Ridge Racer", MB_ICONERROR);
	ExitProcess(1);
}

void rr_exit(int code) { rr_fatal("O jogo parou (exit %d): erro de disco?", code); }

/* ---- controle -------------------------------------------------------------- */

static u8 *pad_rx;
static u8 pads[2][8];

void rr_InitPAD(u8 *a, int la, u8 *b, int lb)
{
	pad_rx = a;
	memset(a, 0xFF, 8);
	memset(b, 0xFF, 8);
	PadInitDirect(pads[0], pads[1]);
}

void rr_StartPAD(void) { PadStartCom(); }

/* Teclas aceitas alem das do PsyCross (setas, Z X C V...), pela posicao fisica. */
static const struct { u8 key, byte, mask; } keymap[] = {
	{ SDL_SCANCODE_W, 2, 0x10 }, { SDL_SCANCODE_D, 2, 0x20 },	/* cima, direita */
	{ SDL_SCANCODE_S, 2, 0x40 }, { SDL_SCANCODE_A, 2, 0x80 },	/* baixo, esquerda */
	{ SDL_SCANCODE_I, 3, 0x10 }, { SDL_SCANCODE_L, 3, 0x20 },	/* triangulo, circulo */
	{ SDL_SCANCODE_K, 3, 0x40 }, { SDL_SCANCODE_J, 3, 0x80 },	/* X, quadrado */
	{ SDL_SCANCODE_N, 2, 0x01 }, { SDL_SCANCODE_M, 2, 0x08 },	/* select, start */
	{ SDL_SCANCODE_U, 3, 0x04 }, { SDL_SCANCODE_O, 3, 0x08 },	/* L1, R1 */
	{ SDL_SCANCODE_Y, 3, 0x01 }, { SDL_SCANCODE_P, 3, 0x02 },	/* L2, R2 */
};

/* a cada VBlank, como a BIOS */
void pad_poll(void)
{
	const char *k = g_opt.keys;
	const Uint8 *down;
	int i;
	PsyX_UpdateInput();
	if (!pad_rx) return;
	memcpy(pad_rx, pads[0], 4);
	pad_rx[0] = 0;
	pad_rx[1] = 0x41;		/* controle digital: o jogo e' anterior ao analogico */
	down = SDL_GetKeyboardState(NULL);
	for (i = 0; i < sizeof keymap / sizeof *keymap; i++)
		if (down[keymap[i].key]) pad_rx[keymap[i].byte] &= ~keymap[i].mask;
	while (k && *k) {		/* teste: "quadro:mascara" (4 quadros) ou "inicio-fim:mascara" */
		int f, end, m;
		int ok = sscanf(k, "%d-%d:%x", &f, &end, &m) == 3 || (sscanf(k, "%d:%x", &f, &m) == 2 && (end = f + 4));
		if (ok && g_frame >= f && g_frame < end) {
			pad_rx[2] &= ~(m >> 8);
			pad_rx[3] &= ~m;
		}
		k = strchr(k, ',');
		if (k) k++;
	}
}

/* ---- memory card ---------------------------------------------------------- */

typedef struct { char name[20]; s32 attr, size; void *next; s32 head; char system[4]; } DirEntry;
static HANDLE scan = INVALID_HANDLE_VALUE;
static FILE *files[8];

static int host_path(char *out, size_t n, const char *name)
{
	const char *c = strchr(name, ':'), *p;
	name = c ? c + 1 : name;
	for (p = name; *p; p++) if (strchr("\\/:<>|\"", *p)) return 0;
	if (!*name || strstr(name, "..")) return 0;
	CreateDirectoryA("saves", NULL);
	snprintf(out, n, "saves\\%s", name);
	return 1;
}

int rr_open(const char *name, int mode)
{
	char path[300];
	int i;
	if (!host_path(path, sizeof path, name)) return -1;
	for (i = 0; i < 8 && files[i]; i++) ;
	if (i == 8) return -1;
	if (mode & 0x200) {			/* O_CREAT: o arquivo ja nasce com N blocos de 8 KB */
		static const char zero[8192];
		int blocks = mode >> 16;
		if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) return -1;
		files[i] = fopen(path, "w+b");
		while (files[i] && blocks-- > 0) fwrite(zero, sizeof zero, 1, files[i]);
		if (files[i]) rewind(files[i]);
	} else
		files[i] = fopen(path, "r+b");
	return files[i] ? i : -1;
}

int rr_close(int fd)
{
	if (fd < 0 || fd >= 8 || !files[fd]) return -1;
	fclose(files[fd]);
	files[fd] = 0;
	return fd;
}

int rr_read(int fd, void *buf, int n) { return fd < 0 || fd >= 8 || !files[fd] ? -1 : (int)fread(buf, 1, n, files[fd]); }
int rr_write(int fd, const void *buf, int n) { return fd < 0 || fd >= 8 || !files[fd] ? -1 : (int)fwrite(buf, 1, n, files[fd]); }

int rr_rename(const char *from, const char *to)
{
	char a[300], b[300];
	return host_path(a, sizeof a, from) && host_path(b, sizeof b, to) && MoveFileA(a, b);
}

/* O jogo "formata" sempre que nao acha saves. A pasta ja serve como esta; nada
 * e' apagado. */
int rr_format(const char *dev) { CreateDirectoryA("saves", NULL); return 1; }

static DirEntry *entry(DirEntry *d, const WIN32_FIND_DATAA *w)
{
	memset(d, 0, sizeof *d);
	memcpy(d->name, w->cFileName, strnlen(w->cFileName, 20));
	d->size = w->nFileSizeLow;
	return d;
}

DirEntry *rr_nextfile(DirEntry *d)
{
	WIN32_FIND_DATAA w;
	while (scan != INVALID_HANDLE_VALUE && FindNextFileA(scan, &w))
		if (!(w.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return entry(d, &w);
	return 0;
}

DirEntry *rr_firstfile(const char *pattern, DirEntry *d)
{
	WIN32_FIND_DATAA w;
	char path[300];
	if (scan != INVALID_HANDLE_VALUE) { FindClose(scan); scan = INVALID_HANDLE_VALUE; }
	if (!host_path(path, sizeof path, pattern)) return 0;
	scan = FindFirstFileA(path, &w);
	if (scan == INVALID_HANDLE_VALUE) return 0;
	return w.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? rr_nextfile(d) : entry(d, &w);
}
