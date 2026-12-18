/* GS VRAM slot buffer restore and guarded animation binding wrapper. */
#include "common.h"
#include "gfx/tex_ops_a.h"

void tex_ops_a_load_slot_buffers(s32 slot) {
    sceGsLoadImage load_img;

    if (gfx_tex_vram_alt_bank != 0) {
        sceGsSetDefLoadImage(&load_img, 0x3C20, 1, 0, 0, 0, 0x40, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, gfx_tex_slot_clut_cache + (slot << 13));
        sceGsSetDefLoadImage(&load_img, 0x2340, 8, 0, 0, 0, 0x200, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, gfx_tex_slot_pixel_cache + (slot << 16));
    } else {
        sceGsSetDefLoadImage(&load_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, gfx_tex_slot_clut_cache + (slot << 13));
        sceGsSetDefLoadImage(&load_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, gfx_tex_slot_pixel_cache + (slot << 16));
    }
    gfx_tex_vram_alt_bank = (gfx_tex_vram_alt_bank == 0);
}

u8 *tex_ops_a_bind_anim_guarded(s32 guard_flag, u8 *data, TexOpsAModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(guard_flag, data) != 0) {
        printf("%s", (const char *)str_cannot_read_mi2_file);
        return data;
    }
    return gfx_bind_anim_clip(data, model, relocate);
}
