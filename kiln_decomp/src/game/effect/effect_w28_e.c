/* Quick-item icon drawing helper (0x0017A898 - 0x0017AA5B). */
#include "common.h"
#include "eeregs.h"
#include "effect/effect_w28_e.h"

void effect_w28_e_draw_item_icon(s32 icon_id, s32 pos_x, s32 pos_y, s32 shade, s32 alpha, s32 mode) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 pad_x;
    s32 pad_y;

    switch (mode) {
        case 2:
            pad_x = 2;
            pad_y = 1;
            gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);
            break;
        default:
            pad_y = 0;
            pad_x = 0;
            gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
            break;
    }
    rgba[2] = shade;
    rgba[1] = shade;
    rgba[0] = shade;
    rgba[3] = alpha;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    coords[1][3] = 0;
    coords[1][2] = 0;
    coords[0][3] = 0;
    coords[0][2] = 0;
    if (mode != 0) {
        item_upload_icon_tex(icon_id, 0);
        Texture_SendTexFlush();
    }
    {
        s32 left_off = pad_x - 0x6C0;
        s32 top_off = pad_y - 0x790;
        s32 right_off = pad_x + 0x6E0;
        s32 bottom_off = pad_y + 0x7A0;
        coords[0][0] = (pos_x - left_off) * 16;
        coords[0][1] = (pos_y - top_off) * 16;
        coords[1][0] = (pos_x + right_off) * 16;
        coords[1][1] = (pos_y + bottom_off) * 16;
    }
    item_gfx_draw_sprite_quad(rgba, coords, 0x4007FE8555307B00ULL, tex_uv, 0x306B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
