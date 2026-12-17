/* GS VRAM strip shift helpers using scratchpad RAM. */
#include "common.h"
#include "core/game_sys.h"
#include "eeregs.h"

void gs_vram_shift_down(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y) {
    sceGsLoadImage load_img;
    sceGsStoreImage store_img;
    s32 buf_w;
    s32 copy_h;

    buf_w = width / 64;
    copy_h = height - shift_y;
    sceGsSetDefStoreImage(&store_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, (s16)copy_h, (s16)width, (s16)shift_y);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, (Uint128 *)STAGE_SPR_BASE);
    core_gs_vram_copy_reverse(vram_bp, buf_w, psm, 0, 0, width, copy_h, vram_bp, buf_w, psm, 0, shift_y);
    sceGsSetDefLoadImage(&load_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, 0, (s16)width, (s16)shift_y);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, (Uint128 *)STAGE_SPR_BASE);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void gs_vram_shift_right(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_x) {
    sceGsLoadImage load_img;
    sceGsStoreImage store_img;
    s32 buf_w;
    s32 copy_w;

    buf_w = width / 64;
    sceGsSetDefStoreImage(&store_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, 0, (s16)shift_x, (s16)height);
    copy_w = width - shift_x;
    FlushCache(0);
    sceGsExecStoreImage(&store_img, (Uint128 *)STAGE_SPR_BASE);
    core_gs_vram_copy_reverse(vram_bp, buf_w, psm, shift_x, 0, copy_w, height, vram_bp, buf_w, psm, 0, 0);
    sceGsSetDefLoadImage(&load_img, (s16)vram_bp, (s16)buf_w, (s16)psm, (s16)copy_w, 0, (s16)shift_x, (s16)height);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, (Uint128 *)STAGE_SPR_BASE);
}
