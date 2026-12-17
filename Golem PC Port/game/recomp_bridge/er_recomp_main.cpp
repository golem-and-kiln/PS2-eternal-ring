#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "ps2_recomp_pc_hooks.h"
#include "er_port_hooks.h"
#include "ps2_syscalls.h"
#ifdef ER_HAVE_SEMANTIC_BRIDGE
#include "semantic_bridge.h"
#endif

#include <cstdio>
#include <cstring>
#include <vector>

extern "C" {
#include "port/debug.h"
#include "port/host.h"
#include "port/overlay.h"
#include "port/platform.h"
#include "sifdev.h"
}

namespace
{
    void guestSceSifFreeIopHeapOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        setReturnS32(ctx, ::sceSifFreeIopHeap(getRegS32(ctx, 4)));
        ctx->pc = getRegU32(ctx, 31);
    }

    void guestSceMpegDeleteOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)runtime;
        er_bridge::deleteMpegByGuestAddr(rdram, getRegU32(ctx, 4));
        setReturnS32(ctx, 1);
        ctx->pc = getRegU32(ctx, 31);
    }

    float readGuestF32(const uint8_t *rdram, uint32_t addr)
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (off + 4u > PS2_RAM_SIZE)
            return 65535.0f;
        uint32_t bits = 0;
        std::memcpy(&bits, rdram + off, sizeof(bits));
        float f = 0.0f;
        std::memcpy(&f, &bits, sizeof(f));
        return f;
    }

    void guestSceVu0ViewScreenMatrixOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)runtime;
        const uint32_t destAddr = getRegU32(ctx, 4);
        const uint32_t sp = getRegU32(ctx, 29);
        const float farz = readGuestF32(rdram, sp);
        ps2_port_hooks::applyViewScreenMatrix(rdram,
                                              destAddr,
                                              ctx->f[12],
                                              ctx->f[13],
                                              ctx->f[14],
                                              ctx->f[15],
                                              ctx->f[16],
                                              ctx->f[17],
                                              ctx->f[18],
                                              ctx->f[19],
                                              farz);
        ctx->pc = getRegU32(ctx, 31);
    }

    void installGuestFunctionOverride(uint32_t addr, PS2Runtime::RecompiledFunction fn)
    {
        if (addr < g_ps2RecompiledFunctionTableBase || (addr & 3u) != 0u)
            return;
        const uint32_t idx = (addr - g_ps2RecompiledFunctionTableBase) >> 2;
        if (idx < g_ps2RecompiledFunctionTableSlotCount)
            g_ps2RecompiledFunctionTable[idx] = fn;
    }
    uint32_t readLe32(const unsigned char *p)
    {
        return static_cast<uint32_t>(p[0]) |
               (static_cast<uint32_t>(p[1]) << 8) |
               (static_cast<uint32_t>(p[2]) << 16) |
               (static_cast<uint32_t>(p[3]) << 24);
    }

    uint16_t readLe16(const unsigned char *p)
    {
        return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
    }

    int verifyStep0Disc()
    {
        uint32_t cnfLsn = 0, cnfSize = 0;
        uint32_t elfLsn = 0, elfSize = 0;
        uint32_t iopLsn = 0, iopSize = 0;
        uint32_t erdataLsn = 0, erdataSize = 0;
        uint32_t adxLsn = 0, adxSize = 0;
        unsigned char sec[DISC_SECTOR_SIZE];
        unsigned char erToc[4 * DISC_SECTOR_SIZE];

        if (!port_disc_find("\\SYSTEM.CNF", &cnfLsn, &cnfSize) || cnfSize == 0)
        {
            std::fprintf(stderr, "[er-step0] FAIL: missing \\SYSTEM.CNF\n");
            return 1;
        }
        std::memset(sec, 0, sizeof(sec));
        if (!port_disc_read(cnfLsn, 1, sec))
        {
            std::fprintf(stderr, "[er-step0] FAIL: cannot read \\SYSTEM.CNF\n");
            return 1;
        }
        sec[sizeof(sec) - 1] = '\0';
        if (std::strstr(reinterpret_cast<const char *>(sec), "SLUS_200.15") == nullptr)
        {
            std::fprintf(stderr, "[er-step0] FAIL: \\SYSTEM.CNF does not boot SLUS_200.15\n");
            return 1;
        }

        if (!port_disc_find("\\SLUS_200.15", &elfLsn, &elfSize) || elfSize < 0x25C410u)
        {
            std::fprintf(stderr, "[er-step0] FAIL: missing or truncated \\SLUS_200.15 (size=%u)\n", elfSize);
            return 1;
        }
        std::memset(sec, 0, sizeof(sec));
        if (!port_disc_read(elfLsn, 1, sec) || sec[0] != 0x7Fu || sec[1] != 'E' || sec[2] != 'L' || sec[3] != 'F')
        {
            std::fprintf(stderr, "[er-step0] FAIL: \\SLUS_200.15 does not begin with ELF magic\n");
            return 1;
        }

        if (!port_disc_find("\\IOPRP165.IMG", &iopLsn, &iopSize) || iopSize == 0)
        {
            std::fprintf(stderr, "[er-step0] FAIL: missing \\IOPRP165.IMG\n");
            return 1;
        }

        if (!port_disc_find("\\ERDATA.BIN", &erdataLsn, &erdataSize) || erdataSize < 4u * DISC_SECTOR_SIZE)
        {
            std::fprintf(stderr, "[er-step0] FAIL: missing or invalid \\ERDATA.BIN (size=%u)\n", erdataSize);
            return 1;
        }
        std::memset(erToc, 0, sizeof(erToc));
        if (!port_disc_read(erdataLsn, 4, erToc))
        {
            std::fprintf(stderr, "[er-step0] FAIL: cannot read \\ERDATA.BIN header TOC\n");
            return 1;
        }
        const uint32_t erdataSectors = erdataSize / DISC_SECTOR_SIZE;
        uint32_t tocNonempty = 0;
        for (uint32_t i = 0; i < static_cast<uint32_t>(sizeof(erToc) / 8u); ++i)
        {
            const uint32_t off = readLe32(erToc + i * 8u);
            const uint32_t cnt = readLe32(erToc + i * 8u + 4u);
            if (cnt > 0 && off <= erdataSectors && cnt <= erdataSectors - off)
                tocNonempty++;
        }
        if (tocNonempty == 0)
        {
            std::fprintf(stderr, "[er-step0] FAIL: \\ERDATA.BIN header contains zero valid TOC entries\n");
            return 1;
        }

        if (!port_disc_find("\\VOICE\\VOICEALL.ADX", &adxLsn, &adxSize) || adxSize == 0)
        {
            std::fprintf(stderr, "[er-step0] FAIL: missing \\VOICE\\VOICEALL.ADX\n");
            return 1;
        }

        std::printf("[er-step0] PASS SLUS_200.15=%u (lsn=%u) IOPRP165.IMG=%u ERDATA.BIN=%u (lsn=%u, toc_nonempty=%u) VOICEALL.ADX=%u\n",
                    elfSize, elfLsn, iopSize, erdataSize, erdataLsn, tocNonempty, adxSize);
        return 0;
    }

    uint32_t loadSlus20015IntoEeRam()
    {
        uint32_t elfLsn = 0, elfSize = 0;
        if (!port_disc_find("\\SLUS_200.15", &elfLsn, &elfSize) || elfSize < 52u)
        {
            PORT_FATAL("missing \\SLUS_200.15 on Eternal Ring disc");
        }

        const uint32_t sectors = (elfSize + DISC_SECTOR_SIZE - 1u) / DISC_SECTOR_SIZE;
        std::vector<unsigned char> buf(static_cast<size_t>(sectors) * DISC_SECTOR_SIZE);
        if (!port_disc_read(elfLsn, sectors, buf.data()))
        {
            PORT_FATAL("failed reading \\SLUS_200.15 (%u sectors) from disc", sectors);
        }

        if (buf[0] != 0x7Fu || buf[1] != 'E' || buf[2] != 'L' || buf[3] != 'F')
        {
            PORT_FATAL("\\SLUS_200.15 is not a valid ELF");
        }

        const uint32_t entry = readLe32(buf.data() + 0x18u);
        const uint32_t phoff = readLe32(buf.data() + 0x1Cu);
        const uint16_t phentsize = readLe16(buf.data() + 0x2Au);
        const uint16_t phnum = readLe16(buf.data() + 0x2Cu);

        for (uint16_t i = 0; i < phnum; ++i)
        {
            const uint32_t off = phoff + static_cast<uint32_t>(i) * phentsize;
            if (off + 32u > elfSize)
                continue;
            const unsigned char *ph = buf.data() + off;
            const uint32_t pType = readLe32(ph + 0x00u);
            if (pType != 1u) // PT_LOAD
                continue;

            const uint32_t pOffset = readLe32(ph + 0x04u);
            const uint32_t pVaddr = readLe32(ph + 0x08u) & 0x1FFFFFFFu;
            const uint32_t pFilesz = readLe32(ph + 0x10u);
            const uint32_t pMemsz = readLe32(ph + 0x14u);

            if (pVaddr >= PS2_RAM_SIZE || pMemsz > PS2_RAM_SIZE - pVaddr || pOffset + pFilesz > elfSize)
            {
                PORT_FATAL("ELF PT_LOAD segment %u out of range (vaddr=0x%08X memsz=0x%X)", i, pVaddr, pMemsz);
            }
            if (pFilesz > 0u)
                std::memcpy(ee_ram + pVaddr, buf.data() + pOffset, pFilesz);
            if (pMemsz > pFilesz)
                std::memset(ee_ram + pVaddr + pFilesz, 0, pMemsz - pFilesz);
        }

        return entry;
    }
} // namespace

extern "C" int er_game_main(void)
{
    if (port_options.step0_check)
        return verifyStep0Disc();

    if (verifyStep0Disc() != 0)
        return 1;

    PS2Runtime *runtime = PS2Runtime::instance();
    const uint32_t entry = loadSlus20015IntoEeRam();
    if (!runtime->hasFunction(entry))
    {
        PORT_FATAL("no recompiled entry function at 0x%08X", entry);
    }

    installGuestFunctionOverride(0x001D3378u, guestSceSifFreeIopHeapOverride);
    installGuestFunctionOverride(0x001D7B18u, guestSceVu0ViewScreenMatrixOverride);
    installGuestFunctionOverride(0x001DBAD8u, guestSceMpegDeleteOverride);
#ifdef ER_HAVE_SEMANTIC_BRIDGE
    er_install_semantic_overrides(installGuestFunctionOverride);
#endif
    er_port_hooks::installHooks(installGuestFunctionOverride);

    std::fprintf(stderr, "[er-recomp] loaded SLUS_200.15 into ee_ram, booting entry=0x%08X ($gp=0x%08X)\n",
                 entry, runtime->defaultGp());

    R5900Context mainCtx;
    mainCtx.pc = entry;
    SET_GPR_U32(&mainCtx, 28, runtime->defaultGp());
    SET_GPR_U32(&mainCtx, 29, PS2_MAIN_STACK_TOP);
    SET_GPR_U32(&mainCtx, 31, PS2_CALLBACK_RETURN_PC);

    runtime->runLoop(ee_ram, &mainCtx, PS2_CALLBACK_RETURN_PC);
    std::fprintf(stderr, "[er-recomp] main guest thread exited (PC=0x%08X)\n", mainCtx.pc);
    return 0;
}

extern "C" void er_game_state(char *line, size_t size)
{
    if (line && size > 0)
    {
        PS2Runtime *rt = PS2Runtime::instance();
        const R5900Context *ctx = rt ? rt->activeContext() : nullptr;
        std::snprintf(line, size, "recomp pc=0x%08X ra=0x%08X vb=%llu",
                      ctx ? ctx->pc : 0u,
                      ctx ? getRegU32(ctx, 31) : 0u,
                      static_cast<unsigned long long>(port_vblank_count()));
    }
}

extern "C" void er_game_readout(PortGameReadout *out)
{
    if (out != nullptr)
        std::memset(out, 0, sizeof(*out));
}

extern "C" void er_game_dump(FILE *file)
{
    if (file != nullptr)
    {
        PS2Runtime *rt = PS2Runtime::instance();
        const R5900Context *ctx = rt ? rt->activeContext() : nullptr;
        std::fprintf(file, "{\"stage\":\"recomp_live\",\"pc\":\"0x%08X\",\"vblank\":%llu}\n",
                     ctx ? ctx->pc : 0u,
                     static_cast<unsigned long long>(port_vblank_count()));
    }
}
