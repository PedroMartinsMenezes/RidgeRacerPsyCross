/* Tempo de video e apresentacao dos quadros. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "PsyX/common/glad.h"
#include "port.h"

void DrawOTag(void *ot); int StoreImage(void *rect, void *p); int DrawSync(int); int ResetGraph(int); void PsyX_EndScene(void);
extern int g_windowWidth, g_windowHeight;
extern int g_GPUDisabledState; void GR_SwapWindow(void);

#define VBLANK_HZ 59.94
#define HBLANKS   263		/* linhas por campo NTSC */

int g_frame;
static double last_vblank;	/* fim do ultimo VSync(0), em VBlanks */
static double last_query;	/* fim da ultima VSync(1) */
static int count, fast_lines;

static double now(void)
{
	static LARGE_INTEGER f, t0;
	LARGE_INTEGER t;
	if (!f.QuadPart) { QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0); timeBeginPeriod(1); }
	QueryPerformanceCounter(&t);
	return (double)(t.QuadPart - t0.QuadPart) / f.QuadPart * VBLANK_HZ;
}

/* 0: espera o VBlank; 1: linhas desde o ultimo VSync(0); < 0: VBlanks desde o
 * inicio; n: espera n VBlanks. O jogo mede o quadro (2 VBlanks) em linhas. */
int rr_VSync(int mode)
{
	double target, t;
	int lines;

	if (g_opt.fast) {			/* relogio de mentira: cada consulta anda 8 linhas */
		if (mode == 1) return fast_lines += 8;
		if (mode < 0) return count;
		count += 1 + fast_lines / HBLANKS;
		fast_lines = 0;
		pad_poll();
		return 0;
	}
	t = now();
	if (mode < 0) return (int)t;
	lines = (int)((t - last_vblank) * HBLANKS);
	if (mode == 1) {
		/* chamadas seguidas = o laco de espera do jogo: dorme, menos perto do VBlank */
		if (t - last_query < 0.002 && lines < 480) Sleep(lines % HBLANKS < 200 ? 1 : 0);
		last_query = now();
		return lines;
	}
	target = (double)((s64)t + (mode ? mode : 1));
	while ((t = now()) < target)
		Sleep(target - t > 0.15 ? 1 : 0);
	last_vblank = target;
	pad_poll();
	return lines;
}

int rr_ResetGraph(int mode) { return ResetGraph(mode); }

/* --headless: os pixels de uma janela oculta nao sao garantidos, entao tudo o que
 * iria para ela (framebuffer 0) vai para um framebuffer proprio. */
static GLuint offscreen;
static PFNGLBINDFRAMEBUFFERPROC bind_real;
static void APIENTRY bind_offscreen(GLenum target, GLuint fb) { bind_real(target, fb ? fb : offscreen); }

void video_headless(void)
{
	GLuint rb[2];
	glGenRenderbuffers(2, rb);
	glBindRenderbuffer(GL_RENDERBUFFER, rb[0]);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, g_windowWidth, g_windowHeight);
	glBindRenderbuffer(GL_RENDERBUFFER, rb[1]);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, g_windowWidth, g_windowHeight);
	glGenFramebuffers(1, &offscreen);
	glBindFramebuffer(GL_FRAMEBUFFER, offscreen);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rb[0]);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rb[1]);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) rr_fatal("--headless: framebuffer incompleto.");
	bind_real = glad_glBindFramebuffer;
	glad_glBindFramebuffer = bind_offscreen;
}

static void screenshot(void)
{
	char path[600];
	int w = g_windowWidth, h = g_windowHeight, row = (w * 3 + 3) & ~3;
	BITMAPFILEHEADER fh = { 0 };
	BITMAPINFOHEADER ih = { 0 };
	u8 *px = malloc(row * h);
	FILE *f;
	glPixelStorei(GL_PACK_ALIGNMENT, 4);
	glReadPixels(0, 0, w, h, GL_BGR, GL_UNSIGNED_BYTE, px);
	fh.bfType = 0x4D42; fh.bfOffBits = sizeof fh + sizeof ih; fh.bfSize = fh.bfOffBits + row * h;
	ih.biSize = sizeof ih; ih.biWidth = w; ih.biHeight = h; ih.biPlanes = 1; ih.biBitCount = 24;
	snprintf(path, sizeof path, "%s\\%06d.bmp", g_opt.shot_dir, g_frame);
	f = fopen(path, "wb");
	if (f) { fwrite(&fh, sizeof fh, 1, f); fwrite(&ih, sizeof ih, 1, f); fwrite(px, row, h, f); fclose(f); }
	free(px);
	if (g_opt.vram) {
		short r[4] = { 0, 0, 1024, 512 };	/* o RECT do PS1 */
		px = malloc(1024 * 512 * 2);
		StoreImage(r, px);
		snprintf(path, sizeof path, "%s\\%06d.vram", g_opt.shot_dir, g_frame);
		f = fopen(path, "wb");
		if (f) { fwrite(px, 1024 * 2, 512, f); fwrite((void *)0x80010000, 1, 0x1F0000, f); fclose(f); }
		free(px);
	}
}

/* SetDispMask(0): no PS1 a tela fica preta. O PsyCross so deixa de desenhar, e a
 * imagem antiga ficaria nos dois buffers da janela (piscava na abertura da corrida). */
static void blank(void)
{
	GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
	int i;
	if (scissor) glDisable(GL_SCISSOR_TEST);
	for (i = 0; i < 2; i++) {
		glClearColor(0, 0, 0, 1);
		glClear(GL_COLOR_BUFFER_BIT);
		GR_SwapWindow();
	}
	if (scissor) glEnable(GL_SCISSOR_TEST);
}

void rr_DrawOTag(void *ot)
{
	static int was_off;
	if (g_GPUDisabledState && !was_off) blank();
	was_off = g_GPUDisabledState;
	DrawOTag(ot);
	if (g_opt.shot_every && g_frame % g_opt.shot_every == 0) screenshot();
	PsyX_EndScene();
	g_frame++;
	if (g_opt.frames && g_frame >= g_opt.frames) {
		rr_log("fim: %d quadros\n", g_frame);
		exit(0);
	}
}
