/* Captura do RidgeRacerRecomp, incluida por src/decomp_host/gen/input_update.cpp
 * (patches/recomp.patch). Grava, a cada quadro do jogo de um replay:
 *   RR_CAP=arquivo   "RRCP", RAM, scratchpad e VRAM do inicio; depois, por quadro,
 *                    u32 VBlank, 8 bytes do controle e 8192 hashes (blocos de 256 bytes);
 *                    arquivo.gte: os 32 registradores de controle do GTE
 *   RR_CAP_FROM=N    comeca no VBlank N
 *   RR_CAP_VRAM=N    VRAM a cada N quadros (arquivo.NNNNNN.vram)
 *   RR_CAP_DUMP=,A,B,  RAM e scratchpad nesses quadros (arquivo.NNNNNN.ram) */
#include <cstdio>
#include <cstdlib>
#include <cstring>
extern "C" long input_movie_frame_now(void);
extern "C" int input_movie_active(void);
extern "C" const uint16_t *gpu_get_vram(void);

static void rr_cap_file(const char *path, int n, const char *ext, const void *a, size_t la, const void *b, size_t lb)
{
    char name[600];
    if (n < 0) std::snprintf(name, sizeof name, "%s.%s", path, ext);
    else std::snprintf(name, sizeof name, "%s.%06d.%s", path, n, ext);
    if (FILE *f = std::fopen(name, "wb")) {
        std::fwrite(a, 1, la, f);
        if (lb) std::fwrite(b, 1, lb, f);
        std::fclose(f);
    }
}

static void rr_cap_hook(CPUState *cpu)
{
    static const char *const path = std::getenv("RR_CAP"), *const dumps = std::getenv("RR_CAP_DUMP");
    static const char *const s_from = std::getenv("RR_CAP_FROM"), *const s_every = std::getenv("RR_CAP_VRAM");
    static const int from = s_from ? std::atoi(s_from) : 0, every = s_every ? std::atoi(s_every) : 0;
    static FILE *f;
    static int n;
    if (!path || !input_movie_active() || input_movie_frame_now() < from) return;
    const uint8_t *ram = memory_get_ram_ptr(), *sp = memory_get_scratchpad_ptr();
    if (!f) {
        f = std::fopen(path, "wb");
        if (!f) std::abort();
        std::fwrite("RRCP", 1, 4, f);
        std::fwrite(ram, 1, 0x200000, f);
        std::fwrite(sp, 1, 0x400, f);
        std::fwrite(gpu_get_vram(), 1, 0x100000, f);
        rr_cap_file(path, -1, "gte", cpu->gte_ctrl, 128, nullptr, 0);
    }
    static uint32_t h[8192];
    uint32_t mf = (uint32_t)input_movie_frame_now();
    for (int b = 0; b < 8192; b++) {
        uint32_t w[64], x = 2166136261u;
        std::memcpy(w, ram + b * 256, 256);
        for (int i = 0; i < 64; i++) { x = (x ^ w[i]) * 16777619u; x ^= x >> 15; }
        h[b] = x;
    }
    std::fwrite(&mf, 4, 1, f);
    std::fwrite(ram + 0x173170, 1, 8, f);
    std::fwrite(h, 4, 8192, f);
    if (every && n % every == 0) rr_cap_file(path, n, "vram", gpu_get_vram(), 0x100000, nullptr, 0);
    if (dumps) {
        char key[16];
        std::snprintf(key, sizeof key, ",%d,", n);
        if (std::strstr(dumps, key)) rr_cap_file(path, n, "ram", ram, 0x200000, sp, 0x400);
    }
    n++;
    std::fflush(f);
}
