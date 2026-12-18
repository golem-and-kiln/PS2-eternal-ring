/* Font state reset, data loading, and GS glyph texture upload helpers. */
#include "common.h"
#include "eeregs.h"
#include "item/item_act_h.h"
#include <libgraph.h>

void item_act_h_reset_font_state(void) {
    item_hud_hp_trail_val = 0;
    item_hud_prev_hp = 0x270F;
    item_hud_hp_trail_timer = 0;
}

void item_act_h_init_font_data(u8 *font_buf) {
    Texture_UploadTableMode1(6, stage_asset_buf_a, 1);
    save_cd_read_entry(5, item_icon_atlas_buf, 0, 0);
    CdArchive_WaitAll();
    item_font_glyph_buf = font_buf;
    item_hud_hp_trail_timer = 0;
    item_font_sjis_lut = font_buf + 0x108C00;
}

void item_act_h_upload_glyph_tex(void *glyph_data, void *clut_data, s32 flags) {
    sceGsLoadImage load_img;

    sceGsSetDefLoadImage(&load_img, 0x3B20, 0, 0x13, 0, 0, (flags & 0x10) ? 0x18 : 0x10, 0x18);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, glyph_data);
    if (flags & 1) {
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
        sceGsSetDefLoadImage(&load_img, 0x3FFC, 1, 0, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, clut_data);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}

void item_act_h_upload_small_glyph(s32 glyph_idx, s32 load_clut) {
    sceGsLoadImage load_img;

    sceGsSetDefLoadImage(&load_img, 0x3B20, 0, 0x13, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, item_font_glyph_buf + (glyph_idx * 0x100 + 0xBA000));
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
    if (load_clut != 0) {
        sceGsSetDefLoadImage(&load_img, 0x3FFC, 1, 0, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, item_font_glyph_buf);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
