/* VIF1 DMA part submission helper. */
#include "common.h"
#include "eeregs.h"
#include "gfx/gfx_w28_h.h"
#include <stdint.h>

void gfx_w28_h_send_vif1_part(GfxW28HPartDraw *part) {
    u32 chain[32];
    GfxW28HPartHeader *hdr = part->hdr;
    u32 vif_call = hdr->vif_call;

    chain[0] = 0x10000001;
    chain[1] = 0;
    chain[2] = 0;
    chain[3] = 0;
    chain[4] = 0;
    chain[5] = 0;
    chain[6] = 0;
    chain[7] = 0x6C040000;
    chain[8] = 0x30000004;
    chain[9] = (u32)(uintptr_t)hdr->matrix;
    chain[10] = 0;
    chain[11] = 0;
    chain[12] = 0x10000001;
    chain[13] = 0;
    chain[14] = 0;
    chain[15] = 0;
    chain[16] = 0;
    chain[17] = 0;
    chain[18] = 0;
    chain[19] = 0x6C01000C;
    chain[20] = 0x30000001;
    chain[21] = (u32)(uintptr_t)part->vec_40;
    chain[22] = 0;
    chain[23] = 0;
    chain[24] = 0x20000000;
    chain[25] = vif_call;
    chain[26] = 0;
    chain[27] = 0;

    FlushCache(0);
    while (*D1_CHCR & D_CHCR_STR) {
    }
    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (s32)(uintptr_t)chain;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}
