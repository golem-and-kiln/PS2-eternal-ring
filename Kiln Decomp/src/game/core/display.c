/* Display double-buffer swap routines and GIF channel-2 DMA helpers. */
#include <stdint.h>
#include "core/display.h"
#include "eeregs.h"
#include <eekernel.h>

#define DMA_SPR_BANK_BIT       0x80000000U
#define DMA_PHYSICAL_ADDR_MASK 0x7FFFFFFFU

void Display_SwapMainBuffer(void) {
    void *draw_env;

    vsync_even_field = sceGsSyncV(0) == 0;
    if (context1_buffer_half != 0) {
        draw_env = &game_dbuff.draw1;
    } else {
        draw_env = &game_dbuff.draw0;
    }
    sceGsSetHalfOffset(draw_env, 0x800, 0x800, (s16)vsync_even_field);
    FlushCache(0);
    sceGsSwapDBuff(&game_dbuff, context1_buffer_half);
    context1_buffer_half = context1_buffer_half == 0;
}

void Display_SwapBuffers(void) {
    u32 unused[8];
    void *draw_env;

    (void)unused;
    if (stage_control != NULL && stage_control->profile_display != 0) {
        tex_ops_a_load_vram_half(0);
    }
    vsync_even_field = sceGsSyncV(0) == 0;
    if (context1_buffer_half != 0) {
        draw_env = &game_dbuff.draw1;
    } else {
        draw_env = &game_dbuff.draw0;
    }
    sceGsSetHalfOffset(draw_env, 0x800, 0x800, (s16)vsync_even_field);
    FlushCache(0);
    sceGsSwapDBuff(&game_dbuff, context1_buffer_half);
    context1_buffer_half = context1_buffer_half == 0;
    if (context2_buffer_half != 0) {
        draw_env = &game_dbuff_context2.draw1;
    } else {
        draw_env = &game_dbuff_context2.draw0;
    }
    sceGsSetHalfOffset(draw_env, 0x800, 0x800, (s16)vsync_even_field);
    FlushCache(0);
    sceGsSwapDBuff(&game_dbuff_context2, context2_buffer_half);
    context2_buffer_half = context2_buffer_half == 0;
    if (stage_control != NULL && stage_control->profile_display != 0) {
        tex_ops_a_load_vram_half(1);
    }
}

void GifDma_SendSprChain(u32 addr, u32 qwc) {
    while (*D2_CHCR & D_CHCR_STR) {
    }
    *D2_QWC = qwc;
    *D2_MADR = addr | DMA_SPR_BANK_BIT;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

void GifDma_SendNormal(u32 addr, u32 qwc) {
    while (*D2_CHCR & D_CHCR_STR) {
    }
    *D2_QWC = qwc;
    *D2_MADR = (addr & DMA_PHYSICAL_ADDR_MASK) | DMA_SPR_BANK_BIT;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
}

void GifDma_SendChainWithTag(u32 addr, u32 qwc) {
    FlushCache(0);
    while (*D2_CHCR & D_CHCR_STR) {
    }
    *D2_QWC = qwc;
    *D2_MADR = addr & DMA_PHYSICAL_ADDR_MASK;
    *D2_TADR = (u32)(uintptr_t)gif_dma_ret_tag;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}
