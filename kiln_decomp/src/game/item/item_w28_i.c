/* Item preview panel rendering helper. */
#include "common.h"
#include "eeregs.h"
#include "item/item_w28_i.h"
#include <stdint.h>

void item_w28_i_draw_item_preview(s32 category, s32 item_id, s32 pos_x, s32 pos_y) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 desc_id;

    item_draw_menu_window(pos_x, pos_y, 0x108, 8, 0x80);
    if (item_id == 0) {
        return;
    }
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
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
    if (item_act_g_poll_cd_read() == desc_id) {
        gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
        coords[0][3] = 0;
        coords[0][2] = 0;
        coords[1][3] = 0;
        coords[1][2] = 0;
        rgba[2] = 0x80;
        rgba[1] = 0x80;
        rgba[0] = 0x80;
        rgba[3] = 0x80;
        ring_upload_64x64_texture(0, ring_menu_buffer->desc_buf);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        coords[0][0] = (pos_x + 0x6C8) * 16;
        coords[0][1] = (pos_y + 0x794) * 16;
        coords[1][0] = (pos_x + 0x708) * 16;
        coords[1][1] = (pos_y + 0x7B4) * 16;
        item_gfx_draw_sprite_quad(rgba, coords, 0x4007880598006640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
    switch (category) {
    case 0:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 6, (s32)(uintptr_t)(item_info_table + (item_id << 7) + 4), 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x12, (s32)(uintptr_t)(item_info_table + (item_id << 7) + 0x18), 0x555);
        break;
    case 1:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 6, (s32)(uintptr_t)(spell_entry_table + (item_id << 8) + 0x40), 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x12, (s32)(uintptr_t)(spell_entry_table + (item_id << 8) + 0x58), 0x555);
        break;
    case 2:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 6, (s32)(uintptr_t)(magic_info_table + (item_id << 7) + 4), 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x12, (s32)(uintptr_t)(magic_info_table + (item_id << 7) + 0x1C), 0x555);
        break;
    case 3:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 6, (s32)(uintptr_t)(ring_info_table + (item_id << 8) + 0x3C), 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x12, (s32)(uintptr_t)(ring_info_table + (item_id << 8) + 0x50), 0x555);
        break;
    }
}
