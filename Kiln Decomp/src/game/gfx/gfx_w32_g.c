/* Framebuffer GS textured-sprite copy and VRAM tile backup/restore helpers. */
#include "common.h"
#include "eeregs.h"
#include "gfx/gs.h"
#include "gfx/gfx_w32_g.h"
#include <stdint.h>

void gfx_w32_g_copy_vram_1_to_0(void) {
    GfxW32GGifPacket packet;

    *(Uint128 *)&packet.tag = 0;
    packet.tag.nloop = 19;
    packet.tag.eop = 1;
    packet.tag.nreg = 1;
    packet.tag.regs0 = 0xE;

    packet.data[3] = 0;
    packet.data[2] = GS_REG_PRMODECONT;
    packet.data[1] = 0;
    packet.data[0] = 1;

    packet.data[7] = 0;
    packet.data[6] = GS_REG_FRAME_1;
    packet.data[5] = 0;
    packet.data[4] = 0xA0000;

    packet.data[11] = 0;
    packet.data[10] = GS_REG_TEST_1;
    packet.data[9] = 0;
    packet.data[8] = 0;

    packet.data[15] = 0;
    packet.data[14] = GS_REG_SCISSOR_1;
    packet.data[13] = 0x00DF0000;
    packet.data[12] = 0x027F0000;

    packet.data[19] = 0;
    packet.data[18] = GS_REG_ALPHA_1;
    packet.data[17] = 0x30;
    packet.data[16] = 0x64;

    packet.data[23] = 0;
    packet.data[22] = GS_REG_CLAMP_1;
    packet.data[21] = 0;
    packet.data[20] = 5;

    packet.data[27] = 0;
    packet.data[26] = GS_REG_XYOFFSET_1;
    packet.data[25] = 0;
    packet.data[24] = 0;

    packet.data[31] = 0;
    packet.data[30] = 0x46;
    packet.data[29] = 0;
    packet.data[28] = 1;

    packet.data[35] = 0;
    packet.data[34] = GS_REG_PABE;
    packet.data[33] = 0;
    packet.data[32] = 0;

    packet.data[39] = 0;
    packet.data[38] = GS_REG_TEX0_1;
    packet.data[37] = 6;
    packet.data[36] = 0xA80288C0;

    packet.data[43] = 0;
    packet.data[42] = GS_REG_TEX1_1;
    packet.data[41] = 0;
    packet.data[40] = 0x60;

    packet.data[47] = 0;
    packet.data[46] = GS_REG_TEXA;
    packet.data[45] = 0x80;
    packet.data[44] = 0x80;

    packet.data[51] = 0;
    packet.data[50] = GS_REG_RGBAQ;
    packet.data[49] = 0x3F800000;
    packet.data[48] = 0x80808080;

    packet.data[55] = 0;
    packet.data[54] = GS_REG_PRIM;
    packet.data[53] = 0;
    packet.data[52] = 0x15E;

    packet.data[59] = 0;
    packet.data[58] = GS_REG_UV;
    packet.data[57] = 0;
    packet.data[56] = 0x100000;

    packet.data[63] = 0;
    packet.data[62] = 4;
    packet.data[61] = 1;
    packet.data[60] = 0;

    packet.data[67] = 0;
    packet.data[66] = GS_REG_UV;
    packet.data[65] = 0;
    packet.data[64] = 0x0E102800;

    packet.data[71] = 0;
    packet.data[70] = 4;
    packet.data[69] = 0;
    packet.data[68] = 0x0E002800;

    packet.data[75] = 0;
    packet.data[74] = GS_REG_TEXFLUSH;
    packet.data[73] = 0;
    packet.data[72] = 0;

    FlushCache(0);
    *D2_QWC = (s32)packet.tag.nloop + 1;
    *D2_MADR = (u32)(uintptr_t)&packet & EE_PHYSICAL_ADDRESS_MASK;
    FlushCache(0);
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
    while (*D2_CHCR & D_CHCR_STR) {
    }
}

void gfx_w32_g_copy_vram_0_to_1(void) {
    GfxW32GGifPacket packet;

    *(Uint128 *)&packet.tag = 0;
    packet.tag.nloop = 19;
    packet.tag.eop = 1;
    packet.tag.nreg = 1;
    packet.tag.regs0 = 0xE;

    packet.data[3] = 0;
    packet.data[2] = GS_REG_PRMODECONT;
    packet.data[1] = 0;
    packet.data[0] = 1;

    packet.data[7] = 0;
    packet.data[6] = GS_REG_FRAME_1;
    packet.data[5] = 0;
    packet.data[4] = 0xA0046;

    packet.data[11] = 0;
    packet.data[10] = GS_REG_TEST_1;
    packet.data[9] = 0;
    packet.data[8] = 0;

    packet.data[15] = 0;
    packet.data[14] = GS_REG_SCISSOR_1;
    packet.data[13] = 0x00DF0000;
    packet.data[12] = 0x027F0000;

    packet.data[19] = 0;
    packet.data[18] = GS_REG_ALPHA_1;
    packet.data[17] = 0x30;
    packet.data[16] = 0x64;

    packet.data[23] = 0;
    packet.data[22] = GS_REG_CLAMP_1;
    packet.data[21] = 0;
    packet.data[20] = 5;

    packet.data[27] = 0;
    packet.data[26] = GS_REG_XYOFFSET_1;
    packet.data[25] = 0;
    packet.data[24] = 0;

    packet.data[31] = 0;
    packet.data[30] = 0x46;
    packet.data[29] = 0;
    packet.data[28] = 1;

    packet.data[35] = 0;
    packet.data[34] = GS_REG_PABE;
    packet.data[33] = 0;
    packet.data[32] = 0;

    packet.data[39] = 0;
    packet.data[38] = GS_REG_TEX0_1;
    packet.data[37] = 6;
    packet.data[36] = 0xA8028000;

    packet.data[43] = 0;
    packet.data[42] = GS_REG_TEX1_1;
    packet.data[41] = 0;
    packet.data[40] = 0x60;

    packet.data[47] = 0;
    packet.data[46] = GS_REG_TEXA;
    packet.data[45] = 0x80;
    packet.data[44] = 0x80;

    packet.data[51] = 0;
    packet.data[50] = GS_REG_RGBAQ;
    packet.data[49] = 0x3F800000;
    packet.data[48] = 0x80808080;

    packet.data[55] = 0;
    packet.data[54] = GS_REG_PRIM;
    packet.data[53] = 0;
    packet.data[52] = 0x15E;

    packet.data[59] = 0;
    packet.data[58] = GS_REG_UV;
    packet.data[57] = 0;
    packet.data[56] = 0;

    packet.data[63] = 0;
    packet.data[62] = 4;
    packet.data[61] = 1;
    packet.data[60] = 0;

    packet.data[67] = 0;
    packet.data[66] = GS_REG_UV;
    packet.data[65] = 0;
    packet.data[64] = 0x0E002800;

    packet.data[71] = 0;
    packet.data[70] = 4;
    packet.data[69] = 0;
    packet.data[68] = 0x0E002800;

    packet.data[75] = 0;
    packet.data[74] = GS_REG_TEXFLUSH;
    packet.data[73] = 0;
    packet.data[72] = 0;

    FlushCache(0);
    *D2_QWC = (s32)packet.tag.nloop + 1;
    *D2_MADR = (u32)(uintptr_t)&packet & EE_PHYSICAL_ADDRESS_MASK;
    FlushCache(0);
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
    while (*D2_CHCR & D_CHCR_STR) {
    }
}
