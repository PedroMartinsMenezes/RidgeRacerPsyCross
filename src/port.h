/* Interfaces internas do port. */
#ifndef RR_PORT_H
#define RR_PORT_H
#include <stdint.h>
typedef uint8_t u8;  typedef int8_t s8;  typedef uint16_t u16; typedef int16_t s16;
typedef uint32_t u32; typedef int32_t s32; typedef int64_t s64;

#define RAM_BASE   0x80000000u
#define RAM_SIZE   0x00200000u
#define SPAD_BASE  0x1F800000u

typedef struct {
	const char *cue;
	int frames;        /* sai depois de N quadros (0: nunca) */
	int fast;          /* sem esperar o relogio: testes */
	int mute;
	int headless;      /* sem janela: desenha numa imagem fora da tela */
	int vram;          /* grava a VRAM (1024x512, 16 bits) e a RAM desde 0x80010000 com cada captura */
	int shot_every;    /* salva um BMP a cada N quadros */
	const char *shot_dir;
	const char *keys;  /* botoes do PS1 por quadro: "560:0800,950-1500:0040" */
} Options;
extern Options g_opt;
extern int g_frame;    /* quadros apresentados */

void rr_fatal(const char *fmt, ...);
void rr_log(const char *fmt, ...);

/* memory.c */
void mem_init(void);
void mem_load_exe(const u8 *exe, u32 size);

/* mips.c: executa codigo Psy-Q original que esta na RAM */
u32 mips_call(u32 addr, const u32 *args, int nargs);

/* spu.c */
void spu_init(void);
u32  spu_io_read(u32 addr, int size);
void spu_io_write(u32 addr, u32 value, int size);
void spu_dma(u32 madr, u32 bytes, int to_spu);

/* disc.c */
void disc_open(const char *cue);
u8  *disc_read_file(const char *name, u32 *size);
void disc_audio_init(void);

/* system.c */
void pad_poll(void);
void video_headless(void);

int  selftest(void);
#endif
