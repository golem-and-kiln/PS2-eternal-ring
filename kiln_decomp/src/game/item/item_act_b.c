/* Element badge sprite drawing helper. */
#include "common.h"
#include "eeregs.h"
#include "item/item_act_b.h"

void item_act_b_draw_element_badge(s32 elem_idx, s32 pos_x, s32 pos_y) {
    s32 pos[8];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 tex_offset;

    tex_offset = (elem_idx == 1) ? 3 : elem_idx;
    if (elem_idx == 3) {
        tex_offset = 1;
    }
    pos[3] = 0;
    pos[2] = 0;
    pos[7] = 0;
    pos[6] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    ring_upload_menu_texture(tex_offset + 0xB, 0, 0);
    pos[0] = (pos_x + 0x6C0) * 16;
    pos[1] = (pos_y + 0x790) * 16;
    pos[4] = (pos_x + 0x6D0) * 16;
    pos[5] = (pos_y + 0x798) * 16;
    item_gfx_draw_sprite_quad(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
