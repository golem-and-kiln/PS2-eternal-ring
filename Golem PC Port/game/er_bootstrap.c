/* Step-0 bootstrap for Eternal Ring (island-of-no-return).
 * Once src/game/ in er-decomp reaches Step 0 compilation, this bootstrap is replaced
 * by the compiled decompilation's main and game readout/state hooks. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "port/debug.h"
#include "port/overlay.h"
#include "port/platform.h"

static uint32_t read_le32(const unsigned char *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int verify_step0_disc(void) {
    uint32_t cnf_lsn = 0, cnf_size = 0;
    uint32_t elf_lsn = 0, elf_size = 0;
    uint32_t iop_lsn = 0, iop_size = 0;
    uint32_t erdata_lsn = 0, erdata_size = 0;
    uint32_t adx_lsn = 0, adx_size = 0;
    unsigned char sec[DISC_SECTOR_SIZE];
    unsigned char er_toc[4 * DISC_SECTOR_SIZE];
    uint32_t erdata_sectors;
    uint32_t toc_nonempty = 0;
    uint32_t i;

    if (!port_disc_find("\\SYSTEM.CNF", &cnf_lsn, &cnf_size) || cnf_size == 0) {
        fprintf(stderr, "[er-step0] FAIL: missing \\SYSTEM.CNF\n");
        return 1;
    }
    memset(sec, 0, sizeof(sec));
    if (!port_disc_read(cnf_lsn, 1, sec)) {
        fprintf(stderr, "[er-step0] FAIL: cannot read \\SYSTEM.CNF\n");
        return 1;
    }
    sec[sizeof(sec) - 1] = '\0';
    if (strstr((const char *)sec, "SLUS_200.15") == NULL) {
        fprintf(stderr, "[er-step0] FAIL: \\SYSTEM.CNF does not boot SLUS_200.15\n");
        return 1;
    }

    if (!port_disc_find("\\SLUS_200.15", &elf_lsn, &elf_size) || elf_size < 0x25C410u) {
        fprintf(stderr, "[er-step0] FAIL: missing or truncated \\SLUS_200.15 (size=%u)\n", elf_size);
        return 1;
    }
    memset(sec, 0, sizeof(sec));
    if (!port_disc_read(elf_lsn, 1, sec) || sec[0] != 0x7Fu || sec[1] != 'E' || sec[2] != 'L' || sec[3] != 'F') {
        fprintf(stderr, "[er-step0] FAIL: \\SLUS_200.15 does not begin with ELF magic\n");
        return 1;
    }

    if (!port_disc_find("\\IOPRP165.IMG", &iop_lsn, &iop_size) || iop_size == 0) {
        fprintf(stderr, "[er-step0] FAIL: missing \\IOPRP165.IMG\n");
        return 1;
    }

    if (!port_disc_find("\\ERDATA.BIN", &erdata_lsn, &erdata_size) || erdata_size < 4u * DISC_SECTOR_SIZE) {
        fprintf(stderr, "[er-step0] FAIL: missing or invalid \\ERDATA.BIN (size=%u)\n", erdata_size);
        return 1;
    }
    memset(er_toc, 0, sizeof(er_toc));
    if (!port_disc_read(erdata_lsn, 4, er_toc)) {
        fprintf(stderr, "[er-step0] FAIL: cannot read \\ERDATA.BIN header TOC\n");
        return 1;
    }
    erdata_sectors = erdata_size / DISC_SECTOR_SIZE;
    for (i = 0; i < (uint32_t)(sizeof(er_toc) / 8u); i++) {
        uint32_t off = read_le32(er_toc + i * 8u);
        uint32_t cnt = read_le32(er_toc + i * 8u + 4u);

        if (cnt > 0 && off <= erdata_sectors && cnt <= erdata_sectors - off) {
            toc_nonempty++;
        }
    }
    if (toc_nonempty == 0) {
        fprintf(stderr, "[er-step0] FAIL: \\ERDATA.BIN header contains zero valid TOC entries\n");
        return 1;
    }

    if (!port_disc_find("\\VOICE\\VOICEALL.ADX", &adx_lsn, &adx_size) || adx_size == 0) {
        fprintf(stderr, "[er-step0] FAIL: missing \\VOICE\\VOICEALL.ADX\n");
        return 1;
    }

    printf("[er-step0] PASS SLUS_200.15=%u (lsn=%u) IOPRP165.IMG=%u ERDATA.BIN=%u (lsn=%u, toc_nonempty=%u) VOICEALL.ADX=%u\n",
           elf_size, elf_lsn, iop_size, erdata_size, erdata_lsn, toc_nonempty, adx_size);
    return 0;
}

int er_game_main(void) {
    int rc = verify_step0_disc();

    if (port_options.step0_check || rc != 0) {
        return rc;
    }
    fprintf(stderr, "[er-step0] Step-0 disc bootstrap ready; carved decomp TUs not linked yet (pass --step0-check).\n");
    return 0;
}

void er_game_state(char *line, size_t size) {
    if (size > 0) {
        snprintf(line, size, "step0 bootstrap");
    }
}

void er_game_readout(PortGameReadout *out) {
    if (out != NULL) {
        memset(out, 0, sizeof(*out));
    }
}

void er_game_dump(FILE *file) {
    if (file != NULL) {
        fprintf(file, "{\"stage\":\"step0_bootstrap\"}\n");
    }
}
