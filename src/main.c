/* Ridge Racer (SLPS-00001) nativo no Windows: o C do decomp/ sobre o PsyCross. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

Options g_opt;

void PsyX_Initialise(char *, int, int, int);
extern int g_windowHidden;
int  SetVideoMode(int);
void game_main(void);

static LONG WINAPI crash(EXCEPTION_POINTERS *e)
{
	u32 *sp = (u32 *)e->ContextRecord->Esp;
	int i, n = 0;
	rr_log("FALHA %08lX em %08lX, acesso a %08lX, quadro %d\n", e->ExceptionRecord->ExceptionCode, e->ContextRecord->Eip,
		e->ExceptionRecord->NumberParameters > 1 ? e->ExceptionRecord->ExceptionInformation[1] : 0, g_frame);
	for (i = 0; i < 400 && n < 24; i++)		/* retornos provaveis: ver rr.map */
		if (sp[i] > 0x401000 && sp[i] < 0x500000) { rr_log(" %08X", sp[i]); n++; }
	rr_log("\n");
	ExitProcess(3);
}

/* o disco: argumento, ou a primeira linha de disco.txt, ou disco\*.cue */
static const char *cue_here(void)
{
	static char path[1024];
	WIN32_FIND_DATAA w;
	HANDLE h;
	FILE *f = fopen("disco.txt", "r");
	if (f) {
		if (fgets(path, sizeof path, f)) path[strcspn(path, "\r\n")] = 0;
		fclose(f);
		if (path[0]) return path;
	}
	h = FindFirstFileA("disco\\*.cue", &w);
	if (h == INVALID_HANDLE_VALUE) return 0;
	FindClose(h);
	snprintf(path, sizeof path, "disco\\%s", w.cFileName);
	return path;
}

/* Na pasta atual ou, aberto com duplo clique em build\, na raiz do projeto. */
static const char *find_cue(void)
{
	char dir[MAX_PATH], *p;
	const char *cue = cue_here();
	if (cue) return cue;
	GetModuleFileNameA(0, dir, sizeof dir);
	if ((p = strrchr(dir, 0x5C))) strcpy(p, "\\..");
	if (SetCurrentDirectoryA(dir) && (cue = cue_here())) return cue;
	rr_fatal("Nenhum disco encontrado.\n\nPasse o caminho do .cue como argumento, ou escreva-o em disco.txt.");
	return 0;
}

int main(int argc, char **argv)
{
	int i, test = 0;
	u32 size;
	u8 *exe;

	mem_init();		/* antes de tudo, enquanto os enderecos estao livres */
	if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) == FILE_TYPE_UNKNOWN) freopen("rr.log", "w", stdout);

	for (i = 1; i < argc; i++) {
		const char *a = argv[i], *v = i + 1 < argc ? argv[i + 1] : "";
		if (!strcmp(a, "--frames")) g_opt.frames = atoi(v), i++;
		else if (!strcmp(a, "--shots")) g_opt.shot_every = atoi(v), i++;
		else if (!strcmp(a, "--shot-dir")) g_opt.shot_dir = v, i++;
		else if (!strcmp(a, "--keys")) g_opt.keys = v, i++;
		else if (!strcmp(a, "--fast")) g_opt.fast = 1;
		else if (!strcmp(a, "--mute")) g_opt.mute = 1;
		else if (!strcmp(a, "--headless")) g_opt.headless = g_opt.mute = 1;
		else if (!strcmp(a, "--vram")) g_opt.vram = 1;
		else if (!strcmp(a, "--selftest")) test = 1;
		else g_opt.cue = a;
	}
	if (g_opt.headless && !g_opt.frames && !test) {
		rr_log("--headless precisa de --frames N: sem janela nao ha como fechar o jogo.\n");
		return 1;
	}
	if (!g_opt.shot_dir) g_opt.shot_dir = ".";
	disc_open(g_opt.cue ? g_opt.cue : find_cue());
	exe = disc_read_file("PSX.EXE", &size);
	mem_load_exe(exe, size);
	free(exe);
	if (test) return selftest();

	g_windowHidden = g_opt.headless;
	PsyX_Initialise("Ridge Racer", 960, 720, 0);
	if (g_opt.headless) video_headless();
	SetUnhandledExceptionFilter(crash);
	SetVideoMode(0);	/* NTSC */
	spu_init();
	disc_audio_init();
	game_main();
	return 0;
}
