/* Item menu window title and category label drawing helpers. */
#include "common.h"
#include "eeregs.h"
#include "item/item_act_a.h"

void item_act_a_draw_window_title(s32 pos_x, s32 pos_y) {
    s32 pos[8];
    s32 rgba[4];
    f32 tex_uv[4];

    pos[3] = 0;
    pos[2] = 0;
    pos[7] = 0;
    pos[6] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    ring_upload_menu_texture(8, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    pos[0] = (pos_x + 0x6C0) * 16;
    pos[1] = (pos_y + 0x790) * 16;
    pos[4] = (pos_x + 0x740) * 16;
    pos[5] = (pos_y + 0x7D0) * 16;
    item_gfx_draw_sprite_quad(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void item_act_a_draw_category_label(s32 tex_offset, s32 pos_x, s32 pos_y) {
    s32 pos[8];
    s32 rgba[4];
    f32 tex_uv[4];

    pos[3] = 0;
    pos[2] = 0;
    pos[7] = 0;
    pos[6] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    ring_upload_menu_texture(tex_offset + 0x36, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.749f;
    tex_uv[3] = 0.749f;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    pos[0] = (pos_x + 0x6C0) * 16;
    pos[1] = (pos_y + 0x790) * 16;
    pos[4] = (pos_x + 0x6F0) * 16;
    pos[5] = (pos_y + 0x79C) * 16;
    item_gfx_draw_sprite_quad(rgba, pos, 0x4007880559306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
