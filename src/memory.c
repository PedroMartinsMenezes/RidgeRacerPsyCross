/* A memoria do PS1 nos enderecos originais, e o PSX.EXE dentro dela. */
#include <windows.h>
#include <string.h>
#include "port.h"

#define RR_FN(addr, name) extern int name();
#include "gen/functions.inc"
#undef RR_FN

static const struct { u32 addr; int (*fn)(); } functions[] = {
#define RR_FN(addr, name) { addr, name },
#include "gen/functions.inc"
#undef RR_FN
};

/* idiv/div do x86 param o programa em x / 0 e INT_MIN / -1; o MIPS segue em
 * frente com valores definidos, e o jogo conta com isso. */
static LONG CALLBACK div_handler(EXCEPTION_POINTERS *e)
{
	CONTEXT *c = e->ContextRecord;
	DWORD code = e->ExceptionRecord->ExceptionCode;
	const u8 *p = (const u8 *)c->Eip;
	int modrm, mod, rm, len = 2, is_signed;
	s32 a = (s32)c->Eax;

	if (code != EXCEPTION_INT_DIVIDE_BY_ZERO && code != EXCEPTION_INT_OVERFLOW)
		return EXCEPTION_CONTINUE_SEARCH;
	if (p[0] != 0xF7 || (modrm = p[1], ((modrm >> 3) & 7) < 6))
		return EXCEPTION_CONTINUE_SEARCH;
	is_signed = ((modrm >> 3) & 7) == 7;
	mod = modrm >> 6;
	rm = modrm & 7;
	if (mod != 3 && rm == 4) {
		len++;
		if (mod == 0 && (p[2] & 7) == 5) len += 4;
	}
	if (mod == 0 && rm == 5) len += 4;
	if (mod == 1) len += 1;
	if (mod == 2) len += 4;

	if (is_signed && a == INT_MIN && (s32)c->Edx == -1 && code == EXCEPTION_INT_OVERFLOW) {
		c->Edx = 0;			/* INT_MIN / -1: quociente INT_MIN, resto 0 */
	} else {
		c->Edx = a;			/* x / 0: resto x */
		c->Eax = is_signed ? (a < 0 ? 1 : -1) : 0xFFFFFFFFu;
	}
	c->Eip += len;
	return EXCEPTION_CONTINUE_EXECUTION;
}

void mem_init(void)
{
	void *ram = VirtualAlloc((void *)RAM_BASE, RAM_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
	void *spad = VirtualAlloc((void *)SPAD_BASE, 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
	if (ram != (void *)RAM_BASE || spad != (void *)SPAD_BASE)
		rr_fatal("Nao foi possivel reservar a memoria do PS1 (RAM %p, scratchpad %p, erro %lu).\n"
			"Tente abrir o programa de novo.", ram, spad, GetLastError());
	AddVectoredExceptionHandler(1, div_handler);
}

void mem_load_exe(const u8 *exe, u32 size)
{
	u32 dest, len;
	size_t i;

	if (size < 0x800 || memcmp(exe, "PS-X EXE", 8))
		rr_fatal("PSX.EXE invalido.");
	dest = *(const u32 *)(exe + 0x18);
	len = *(const u32 *)(exe + 0x1C);
	if (dest < RAM_BASE || dest + len > RAM_BASE + RAM_SIZE || len + 0x800 > size)
		rr_fatal("PSX.EXE com cabecalho inesperado (%08X, %X bytes).", dest, len);
	memcpy((void *)dest, exe + 0x800, len);

	/* As tabelas do jogo guardam enderecos do PS1 para as funcoes: em cada um
	 * fica um `jmp` para a funcao em C compilada. */
	for (i = 0; i < sizeof functions / sizeof *functions; i++) {
		u8 *at = (u8 *)functions[i].addr;
		at[0] = 0xE9;
		*(s32 *)(at + 1) = (s32)((u32)functions[i].fn - (functions[i].addr + 5));
	}
	FlushInstructionCache(GetCurrentProcess(), (void *)dest, len);
}
