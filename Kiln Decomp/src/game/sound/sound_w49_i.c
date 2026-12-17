/* Horizontal UI border line drawing helper. */
#include "common.h"
#include "eeregs.h"
#include "sound/sound_w49_i.h"

void sound_w49_i_draw_hline(s32 pos_x, s32 pos_y, s32 width, s32 alpha) {
    s32 pos[8];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    rgba[3] = alpha;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    pos[3] = 0;
    pos[2] = 0;
    pos[7] = 0;
    pos[6] = 0;
    ring_upload_menu_texture(6, 0, 0);
    x_end = width + 0x6C0;
    tex_uv[0] = 0.5f;
    tex_uv[2] = 0.6f;
    tex_uv[3] = 0.15f;
    tex_uv[1] = 0.0f;
    pos[0] = (pos_x + 0x6C0) * 16;
    pos[1] = (pos_y + 0x790) * 16;
    pos[4] = (pos_x + x_end) * 16;
    pos[5] = (pos_y + 0x791) * 16;
    item_gfx_draw_sprite_quad(rgba, (s32 (*)[4])pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
