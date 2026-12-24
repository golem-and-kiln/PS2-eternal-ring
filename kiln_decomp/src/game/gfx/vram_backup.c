/* Saves and restores the two scratch GS VRAM texture pages (0x2640 and 0x3C40) to EE RAM. */
#include "common.h"
#include "eeregs.h"
#include "gfx/vram_backup.h"

#define VRAM_WAIT_TRANSFER_IDLE() \
    do { \
        while (((*D2_CHCR & D_CHCR_STR) != 0) || ((*GIF_STAT & GIF_STAT_APATH) != 0)) { \
        } \
    } while (0)

/* Copies the 256x128 and 256x64 32-bit VRAM pages out to EE backup buffers. */
void Vram_SaveTexturePages(void) {
    VramGsStoreImage transfer;

    sceGsSetDefStoreImage(
        &transfer,
        VRAM_PAGE_PRIMARY_ADDR,
        VRAM_PAGE_BUF_WIDTH,
        VRAM_PSMCT32,
        0,
        0,
        VRAM_PAGE_WIDTH,
        VRAM_PAGE_PRIMARY_HEIGHT);
    FlushCache(0);
    sceGsExecStoreImage(&transfer, model_proj_vert_buf);
    VRAM_WAIT_TRANSFER_IDLE();

    sceGsSetDefStoreImage(
        &transfer,
        VRAM_PAGE_SECONDARY_ADDR,
        VRAM_PAGE_BUF_WIDTH,
        VRAM_PSMCT32,
        0,
        0,
        VRAM_PAGE_WIDTH,
        VRAM_PAGE_SECONDARY_HEIGHT);
    FlushCache(0);
    sceGsExecStoreImage(&transfer, model_lit_color_buf);
    VRAM_WAIT_TRANSFER_IDLE();
}

/* Uploads the two backed-up EE buffers back into GS VRAM at pages 0x2640 and 0x3C40. */
void Vram_RestoreTexturePages(void) {
    VramGsLoadImage transfer;

    sceGsSetDefLoadImage(
        &transfer,
        VRAM_PAGE_PRIMARY_ADDR,
        VRAM_PAGE_BUF_WIDTH,
        VRAM_PSMCT32,
        0,
        0,
        VRAM_PAGE_WIDTH,
        VRAM_PAGE_PRIMARY_HEIGHT);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, model_proj_vert_buf);
    VRAM_WAIT_TRANSFER_IDLE();

    sceGsSetDefLoadImage(
        &transfer,
        VRAM_PAGE_SECONDARY_ADDR,
        VRAM_PAGE_BUF_WIDTH,
        VRAM_PSMCT32,
        0,
        0,
        VRAM_PAGE_WIDTH,
        VRAM_PAGE_SECONDARY_HEIGHT);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, model_lit_color_buf);
    VRAM_WAIT_TRANSFER_IDLE();
}
