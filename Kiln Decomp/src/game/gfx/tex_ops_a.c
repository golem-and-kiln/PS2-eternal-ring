/* GS VRAM texture page load and store transfers. */
#include "common.h"
#include "eeregs.h"
#include "gfx/tex_ops_a.h"

void tex_ops_a_load_vram_pair(s32 use_alt) {
    sceGsLoadImage load_img;

    *TEX_OPS_A_GIF_MODE |= 4;
    if (use_alt != 0) {
        sceGsSetDefLoadImage(&load_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, memory_arena->vram_buf_b);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }
        sceGsSetDefLoadImage(&load_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, memory_arena->vram_buf_b + 0x40000);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }
        return;
    }
    sceGsSetDefLoadImage(&load_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, memory_arena->vram_buf_a);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
    sceGsSetDefLoadImage(&load_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, memory_arena->vram_buf_a + 0x40000);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void tex_ops_a_store_vram_pair(s32 use_alt) {
    sceGsStoreImage store_img;

    if (use_alt != 0) {
        sceGsSetDefStoreImage(&store_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecStoreImage(&store_img, memory_arena->vram_buf_b);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }
        sceGsSetDefStoreImage(&store_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecStoreImage(&store_img, memory_arena->vram_buf_b + 0x40000);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }
        return;
    }
    sceGsSetDefStoreImage(&store_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, memory_arena->vram_buf_a);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
    sceGsSetDefStoreImage(&store_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, memory_arena->vram_buf_a + 0x40000);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void tex_ops_a_load_vram_half(s32 slot) {
    *TEX_OPS_A_GIF_MODE |= 4;
    if (slot == 0) {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->vram_buf_a);
    } else if (slot == 1) {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->vram_buf_a + 0x40000);
    } else if (slot == 2) {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->vram_buf_b + 0x20);
    } else {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->vram_buf_b + 0x40020);
    }
}
