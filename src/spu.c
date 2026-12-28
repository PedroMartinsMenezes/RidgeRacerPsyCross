/* Registradores da SPU, escritos pela libsnd original, traduzidos para a libspu
 * do PsyCross (OpenAL). O PsyCross nao tem ADSR: soltar a nota corta o som. */
#include <stdlib.h>
#include <string.h>
#include "psx/types.h"
#include "psx/libspu.h"
#include "port.h"

static u16 regs[0x200];		/* 0x1F801C00..0x1F801FFF */
static u32 xfer;			/* endereco da transferencia, em bytes */
static u8 fifo[64];
static int fifo_len;
static int ready;

void spu_init(void)
{
	SpuCommonAttr c;
	if (g_opt.mute) return;
	SpuInit();
	atexit(SpuQuit);		/* sem isso o OpenAL as vezes aborta ao fechar o programa */
	memset(&c, 0, sizeof c);
	c.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR;
	c.mvol.left = c.mvol.right = 0x3FFF;
	SpuSetCommonAttr(&c);
	ready = 1;
}

static void upload(u8 *p, u32 n)
{
	if (ready) {
		SpuSetTransferStartAddr(xfer);
		SpuWrite(p, n);
	}
	xfer = (xfer + n) & 0x7FFFF;
}

void spu_dma(u32 madr, u32 bytes, int to_spu)
{
	if (to_spu) upload((u8 *)madr, bytes);
	else { memset((void *)madr, 0, bytes); xfer = (xfer + bytes) & 0x7FFFF; }
}

static s16 volume(u16 v)
{
	if (v & 0x8000) return 0x3FFF;		/* varredura de volume: nao usada pelo jogo */
	return (s16)(v << 1) >> 1;
}

static void set_voice(int v, unsigned mask)
{
	SpuVoiceAttr a;
	u16 *r = &regs[v * 8];
	if (!ready) return;
	memset(&a, 0, sizeof a);
	a.voice = 1u << v;
	a.mask = mask;
	a.volume.left = volume(r[0]);
	a.volume.right = volume(r[1]);
	a.pitch = r[2] & 0x3FFF;
	a.addr = r[3] << 3;
	SpuSetVoiceAttr(&a);
}

u32 spu_io_read(u32 addr, int size)
{
	u32 o = addr & 0x3FF, v;
	if (o == 0x1AE) v = regs[0x1AA / 2] & 0x3F;		/* SPUSTAT: pronta */
	else if (o < 0x180 && (o & 15) == 12)			/* envelope da voz */
		v = ready && SpuGetKeyStatus(1u << (o >> 4)) == SPU_ON ? 0x7FFF : 0;
	else v = regs[o / 2];
	if (size == 4) v |= (u32)regs[o / 2 + 1] << 16;
	return v;
}

static void write16(u32 o, u16 v)
{
	regs[o / 2] = v;
	if (o < 0x180) {
		int voice = o >> 4;
		if ((o & 15) == 0 || (o & 15) == 2) set_voice(voice, SPU_VOICE_VOLL | SPU_VOICE_VOLR);
		if ((o & 15) == 4) set_voice(voice, SPU_VOICE_PITCH);
		return;
	}
	switch (o) {
	case 0x184: case 0x186:
		if (ready) SpuSetReverbModeDepth((s16)regs[0x184 / 2], (s16)regs[0x186 / 2]);
		break;
	case 0x188: case 0x18A: {			/* KON */
		u32 bits = o == 0x188 ? v : (u32)(v & 0xFF) << 16;
		int i;
		for (i = 0; i < 24; i++) if (bits >> i & 1)
			set_voice(i, SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA);
		if (ready && bits) SpuSetKey(SPU_ON, bits);
		break;
	}
	case 0x18C: case 0x18E: {			/* KOFF */
		u32 bits = o == 0x18C ? v : (u32)(v & 0xFF) << 16;
		if (ready && bits) SpuSetKey(SPU_OFF, bits);
		break;
	}
	case 0x198: case 0x19A: {			/* vozes com reverb */
		u32 on = regs[0x198 / 2] | (u32)(regs[0x19A / 2] & 0xFF) << 16;
		if (ready) { SpuSetReverbVoice(SPU_ON, on); SpuSetReverbVoice(SPU_OFF, ~on & 0xFFFFFF); }
		break;
	}
	case 0x1A6: xfer = v << 3; fifo_len = 0; break;
	case 0x1A8:						/* escrita sem DMA */
		*(u16 *)(fifo + fifo_len) = v;
		if ((fifo_len += 2) == sizeof fifo) { upload(fifo, fifo_len); fifo_len = 0; }
		break;
	case 0x1AA:
		if (fifo_len) { upload(fifo, fifo_len); fifo_len = 0; }
		if (ready) SpuSetReverb(v & 0x80 ? SPU_ON : SPU_OFF);
		break;
	}
}

void spu_io_write(u32 addr, u32 v, int size)
{
	u32 o = addr & 0x3FE;
	write16(o, (u16)v);
	if (size == 4) write16(o + 2, (u16)(v >> 16));
}

u32 SsUtSetReverbType(u32, u32, u32, u32, u32, u32, u32, u32);	/* mips.c */

int rr_SsUtSetReverbType(int type)
{
	int r = SsUtSetReverbType(type, 0, 0, 0, 0, 0, 0, 0);
	if (ready && type >= 0 && type < SPU_REV_MODE_MAX) SpuSetReverbModeType(type);
	return r;
}
