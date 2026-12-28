/* Ponte para o codigo Psy-Q original: um interpretador MIPS I pequeno. So as
 * funcoes de biblioteca de bridge.inc passam por aqui; o jogo e' C compilado.
 * Os ponteiros sao os mesmos dos dois lados, entao as bibliotecas leem e
 * escrevem direto na memoria do programa. A GTE e' a do PsyCross. */
#include "port.h"

/* PsyCross */
void MTC2(unsigned value, int reg); void CTC2(unsigned value, int reg);
unsigned MFC2(int reg); unsigned CFC2(int reg); int doCOP2(int op);

#define RETURN_PC 0xBFC0DEA0u	/* $ra da chamada: o fim */
#define GUEST_SP  0x801FFF00u	/* a pilha do PS1, que o jogo em C nao usa */
#define MAX_STEPS 50000000u

static u32 io_regs[0x400];	/* 0x1F801000..: o que nao e' SPU nem DMA so guarda */

static int is_io(u32 a) { return (a & 0x1FFFF000u) == 0x1F801000u; }

static u32 translate(u32 a)
{
	if (a - 0xA0000000u < RAM_SIZE) return a - 0x20000000u;
	if (a < RAM_SIZE && a < 0x10000u) return a | RAM_BASE;	/* kernel; acima disso e' memoria do PC */
	return a;
}

static u32 io_read(u32 a, int size)
{
	a = 0x1F800000u | (a & 0xFFFF);
	if (a >= 0x1F801C00u && a < 0x1F802000u) return spu_io_read(a, size);
	return (io_regs[(a & 0xFFF) >> 2] >> ((a & 3) * 8)) & (size == 4 ? ~0u : (1u << (size * 8)) - 1);
}

static void io_write(u32 a, u32 v, int size)
{
	u32 *r, sh, m;
	a = 0x1F800000u | (a & 0xFFFF);
	if (a >= 0x1F801C00u && a < 0x1F802000u) { spu_io_write(a, v, size); return; }
	r = &io_regs[(a & 0xFFF) >> 2];
	sh = (a & 3) * 8;
	m = (size == 4 ? ~0u : (1u << (size * 8)) - 1) << sh;
	*r = (*r & ~m) | ((v << sh) & m);
	if (a == 0x1F8010C8u && (*r & 0x01000000u)) {	/* DMA4 (SPU): na hora */
		u32 bcr = io_regs[0xC4 >> 2], n = bcr & 0xFFFF, blocks = bcr >> 16;
		spu_dma(RAM_BASE | (io_regs[0xC0 >> 2] & 0x1FFFFF), n * (blocks ? blocks : 1) * 4, *r & 1);
		*r &= ~0x11000000u;
	}
	if (a == 0x1F8010F4u)
		*r = v & 0x00FFFFFFu;			/* DICR: nenhuma interrupcao pendente */
}

static u32 ld(u32 a, int size)
{
	if (is_io(a)) return io_read(a, size);
	a = translate(a);
	return size == 1 ? *(u8 *)a : size == 2 ? *(u16 *)a : *(u32 *)a;
}

static void st(u32 a, u32 v, int size)
{
	if (is_io(a)) { io_write(a, v, size); return; }
	a = translate(a);
	if (size == 1) *(u8 *)a = (u8)v; else if (size == 2) *(u16 *)a = (u16)v; else *(u32 *)a = v;
}

/* As poucas chamadas de BIOS que as bibliotecas fazem: eventos sempre prontos,
 * porque aqui toda transferencia termina na hora. */
static u32 bios(u32 table, u32 fn, u32 *r)
{
	static u8 seen[3][256];
	int t = table == 0xA0 ? 0 : table == 0xB0 ? 1 : 2;
	if (table == 0xB0) switch (fn) {
	case 0x07: return 0;			/* DeliverEvent */
	case 0x08: return 0xF1000000u;		/* OpenEvent */
	case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: return 1;
	}
	if (table == 0xA0 && fn == 0x3F) return 0;	/* printf */
	if (!seen[t][fn & 255]) {
		seen[t][fn & 255] = 1;
		rr_log("bios %X(%02X) sem efeito, args %08X %08X\n", table, fn, r[4], r[5]);
	}
	return 0;
}

u32 mips_call(u32 entry, const u32 *args, int nargs)
{
	u32 r[32] = { 0 }, hi = 0, lo = 0, pc = entry, npc = entry + 4, steps = 0;
	int i;

	r[29] = GUEST_SP - 64;
	r[31] = RETURN_PC;
	for (i = 0; i < nargs; i++) {
		if (i < 4) r[4 + i] = args[i];
		else *(u32 *)(r[29] + 16 + (i - 4) * 4) = args[i];
	}

	while (pc != RETURN_PC) {
		u32 op, rs, rt, rd, sh, cur = pc;
		s32 imm;
		u32 a, v;

		if (++steps > MAX_STEPS) rr_fatal("Ponte: a funcao %08X nao terminou (pc %08X).", entry, pc);
		if ((pc & 0x1FFFFFFF) < 0x100) {
			r[2] = bios(pc & 0xFF, r[9], r);
			pc = r[31]; npc = pc + 4;
			continue;
		}
		if (pc < 0x8003FA94u || pc >= 0x800591F8u)
			rr_fatal("Ponte: a funcao %08X saiu das bibliotecas (pc %08X, ra %08X).", entry, pc, r[31]);
		op = *(u32 *)pc;
		pc = npc; npc += 4;
		rs = (op >> 21) & 31; rt = (op >> 16) & 31; rd = (op >> 11) & 31; sh = (op >> 6) & 31;
		imm = (s16)op;
#define BRANCH(c) do { if (c) npc = pc + (imm << 2); } while (0)
		switch (op >> 26) {
		case 0x00:
			switch (op & 63) {
			case 0x00: r[rd] = r[rt] << sh; break;
			case 0x02: r[rd] = r[rt] >> sh; break;
			case 0x03: r[rd] = (s32)r[rt] >> sh; break;
			case 0x04: r[rd] = r[rt] << (r[rs] & 31); break;
			case 0x06: r[rd] = r[rt] >> (r[rs] & 31); break;
			case 0x07: r[rd] = (s32)r[rt] >> (r[rs] & 31); break;
			case 0x08: npc = r[rs]; break;
			case 0x09: v = r[rs]; r[rd] = pc + 4; npc = v; break;
			case 0x0C: if (r[4] == 1) r[2] = 1; break;	/* Enter/ExitCriticalSection */
			case 0x0D: rr_fatal("Ponte: break em %08X.", cur); break;
			case 0x10: r[rd] = hi; break;
			case 0x11: hi = r[rs]; break;
			case 0x12: r[rd] = lo; break;
			case 0x13: lo = r[rs]; break;
			case 0x18: { s64 m = (s64)(s32)r[rs] * (s32)r[rt]; lo = (u32)m; hi = (u32)(m >> 32); break; }
			case 0x19: { uint64_t m = (uint64_t)r[rs] * r[rt]; lo = (u32)m; hi = (u32)(m >> 32); break; }
			case 0x1A:
				if (!r[rt]) { hi = r[rs]; lo = (s32)r[rs] < 0 ? 1 : ~0u; }
				else if (r[rs] == 0x80000000u && r[rt] == ~0u) { lo = r[rs]; hi = 0; }
				else { lo = (s32)r[rs] / (s32)r[rt]; hi = (s32)r[rs] % (s32)r[rt]; }
				break;
			case 0x1B:
				if (!r[rt]) { hi = r[rs]; lo = ~0u; }
				else { lo = r[rs] / r[rt]; hi = r[rs] % r[rt]; }
				break;
			case 0x20: case 0x21: r[rd] = r[rs] + r[rt]; break;
			case 0x22: case 0x23: r[rd] = r[rs] - r[rt]; break;
			case 0x24: r[rd] = r[rs] & r[rt]; break;
			case 0x25: r[rd] = r[rs] | r[rt]; break;
			case 0x26: r[rd] = r[rs] ^ r[rt]; break;
			case 0x27: r[rd] = ~(r[rs] | r[rt]); break;
			case 0x2A: r[rd] = (s32)r[rs] < (s32)r[rt]; break;
			case 0x2B: r[rd] = r[rs] < r[rt]; break;
			default: goto bad;
			}
			break;
		case 0x01:
			v = r[rs];
			if (rt & 0x10) r[31] = pc + 4;
			if (rt & 1) BRANCH((s32)v >= 0); else BRANCH((s32)v < 0);
			break;
		case 0x03: r[31] = pc + 4;	/* fallthrough */
		case 0x02: npc = (pc & 0xF0000000u) | ((op & 0x3FFFFFF) << 2); break;
		case 0x04: BRANCH(r[rs] == r[rt]); break;
		case 0x05: BRANCH(r[rs] != r[rt]); break;
		case 0x06: BRANCH((s32)r[rs] <= 0); break;
		case 0x07: BRANCH((s32)r[rs] > 0); break;
		case 0x08: case 0x09: r[rt] = r[rs] + imm; break;
		case 0x0A: r[rt] = (s32)r[rs] < imm; break;
		case 0x0B: r[rt] = r[rs] < (u32)imm; break;
		case 0x0C: r[rt] = r[rs] & (u16)op; break;
		case 0x0D: r[rt] = r[rs] | (u16)op; break;
		case 0x0E: r[rt] = r[rs] ^ (u16)op; break;
		case 0x0F: r[rt] = op << 16; break;
		case 0x10: if (!(rs & 4)) r[rt] = 0; break;	/* cop0: status = 0 */
		case 0x12:
			if (op & 0x02000000u) doCOP2(op & 0x1FFFFFF);
			else if (rs == 0) r[rt] = MFC2(rd);
			else if (rs == 2) r[rt] = CFC2(rd);
			else if (rs == 4) MTC2(r[rt], rd);
			else if (rs == 6) CTC2(r[rt], rd);
			else goto bad;
			break;
		case 0x20: r[rt] = (s32)(s8)ld(r[rs] + imm, 1); break;
		case 0x21: r[rt] = (s32)(s16)ld(r[rs] + imm, 2); break;
		case 0x22: a = r[rs] + imm; v = ld(a & ~3u, 4);
			switch (a & 3) {
			case 0: r[rt] = (r[rt] & 0x00FFFFFF) | (v << 24); break;
			case 1: r[rt] = (r[rt] & 0x0000FFFF) | (v << 16); break;
			case 2: r[rt] = (r[rt] & 0x000000FF) | (v << 8); break;
			case 3: r[rt] = v; break;
			} break;
		case 0x23: r[rt] = ld(r[rs] + imm, 4); break;
		case 0x24: r[rt] = ld(r[rs] + imm, 1); break;
		case 0x25: r[rt] = ld(r[rs] + imm, 2); break;
		case 0x26: a = r[rs] + imm; v = ld(a & ~3u, 4);
			switch (a & 3) {
			case 0: r[rt] = v; break;
			case 1: r[rt] = (r[rt] & 0xFF000000) | (v >> 8); break;
			case 2: r[rt] = (r[rt] & 0xFFFF0000) | (v >> 16); break;
			case 3: r[rt] = (r[rt] & 0xFFFFFF00) | (v >> 24); break;
			} break;
		case 0x28: st(r[rs] + imm, r[rt], 1); break;
		case 0x29: st(r[rs] + imm, r[rt], 2); break;
		case 0x2A: a = r[rs] + imm; for (i = a & 3; i >= 0; i--) st((a & ~3u) + i, r[rt] >> (24 - ((a & 3) - i) * 8), 1); break;
		case 0x2B: st(r[rs] + imm, r[rt], 4); break;
		case 0x2E: a = r[rs] + imm; for (i = a & 3; i < 4; i++) st((a & ~3u) + i, r[rt] >> ((i - (a & 3)) * 8), 1); break;
		case 0x32: MTC2(ld(r[rs] + imm, 4), rt); break;
		case 0x3A: st(r[rs] + imm, MFC2(rt), 4); break;
		default:
		bad:
			rr_fatal("Ponte: instrucao %08X em %08X.", op, cur);
		}
		r[0] = 0;
	}
	return r[2];
}

/* As funcoes com o nome que o jogo chama. Oito argumentos bastam a todas; o
 * chamador limpa a pilha (cdecl), entao ler a mais nao tem efeito. */
#define RR_BRIDGE(addr, name) \
	u32 __cdecl name(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) \
	{ u32 a[8]; a[0]=a0; a[1]=a1; a[2]=a2; a[3]=a3; a[4]=a4; a[5]=a5; a[6]=a6; a[7]=a7; return mips_call(addr, a, 8); }
#include "bridge.inc"
