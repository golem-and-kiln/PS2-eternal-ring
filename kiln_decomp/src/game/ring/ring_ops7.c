/* Ring VRAM texture upload and description loading helpers. */
#include "ring/ring_ops.h"
#include "gfx/texture.h"
#include <eeregs.h>
#include <libgraph.h>
#include <eekernel.h>

void ring_upload_64x64_texture(s32 tex_vram, void *tex_data) {
    sceGsLoadImage load_img;
    s32 target_tex;

    Texture_SendTexFlush();
    target_tex = 0x2640;
    if (tex_vram != 0) {
        target_tex = tex_vram;
    }
    sceGsSetDefLoadImage(&load_img, target_tex, 1, 0, 0, 0, 0x40, 0x40);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, tex_data);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void ring_upload_256x64_texture(s32 tex_vram, void *tex_data) {
    sceGsLoadImage load_img;
    s32 target_tex;

    Texture_SendTexFlush();
    target_tex = 0x2640;
    if (tex_vram != 0) {
        target_tex = tex_vram;
    }
    sceGsSetDefLoadImage(&load_img, target_tex, 4, 0, 0, 0, 0x100, 0x40);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, tex_data);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void ring_load_category_desc(s32 category, s32 item_id) {
    s8 unused_buf[0x80];
    s32 desc_id;

    (void)unused_buf;
    if (item_id == 0) {
        return;
    }
    if (category == 0) {
        desc_id = item_id + 0x44C;
    }
    if (category == 1) {
        desc_id = item_id + 0x64;
    }
    if (category == 2) {
        desc_id = item_id + 0x3E8;
    }
    if (category == 3) {
        desc_id = item_id + 0x384;
    }
    if (category == 1 && item_id == 0x7F) {
        desc_id = 0x64;
    }
    item_act_g_request_cd_read(desc_id, ring_menu_buffer->desc_buf);
}

void ring_load_ring_desc(s32 ring_id, void *dst) {
    s8 unused_buf[0x80];

    (void)unused_buf;
    if (ring_id == 0x7F) {
        item_act_g_request_cd_read(0x12C, dst);
    } else {
        item_act_g_request_cd_read(ring_id + 0x12C, dst);
    }
}

void ring_load_magic_desc(s32 magic_id) {
    s8 unused_buf[0x80];

    (void)unused_buf;
    item_act_g_request_cd_read(magic_id + 0x10, stage_asset_buf_a);
}
