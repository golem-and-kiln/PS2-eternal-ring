/* Bordered menu window rendering, animated cursor sprite update, and 3-slice menu/gem bar drawing. */
#include "common.h"
#include "eeregs.h"
#include "item/item_window_and_cursor_ui.h"

static void item_draw_ui_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv,
                              s32 left, s32 top, s32 right, s32 bottom) {
    coords[0][0] = left;
    coords[0][1] = top;
    coords[1][0] = right;
    coords[1][1] = bottom;
    item_gfx_draw_sprite_quad(rgba, coords, prim, tex_uv, 0x302B4000U, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static void item_draw_three_slice_bar(s32 *rgba, s32 (*coords)[4], s32 pos_x, s32 pos_y, s32 width) {
    f32 tex_uv[4];
    s32 top;
    s32 bottom;
    s32 mid_left;
    s32 mid_right;

    top = (pos_y + 0x790) * 16;
    bottom = (pos_y + 0x7A0) * 16;
    mid_left = (pos_x + 0x6F0) * 16;
    mid_right = (pos_x + width + 0x6F0) * 16;

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.3749f;
    tex_uv[3] = 1.0f;
    item_draw_ui_quad(rgba, coords, 0x400788055D30A640ULL, tex_uv,
                      (pos_x + 0x6C0) * 16, top, mid_left, bottom);

    tex_uv[0] = 0.375f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.6249f;
    tex_uv[3] = 1.0f;
    item_draw_ui_quad(rgba, coords, 0x400788055D30A640ULL, tex_uv,
                      mid_left, top, mid_right, bottom);

    tex_uv[0] = 0.625f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    item_draw_ui_quad(rgba, coords, 0x400788055D30A640ULL, tex_uv,
                      mid_right, top, (pos_x + width + 0x720) * 16, bottom);
}

void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 backdrop_scaled;
    s32 left_outer;
    s32 left_inner;
    s32 right_inner;
    s32 right_outer;
    s32 top_outer;
    s32 top_inner;
    s32 bottom_inner;
    s32 bottom_outer;
    s32 i;

    if (alpha >= 1000) {
        backdrop_scaled = (alpha % 1000) * 3;
    } else {
        backdrop_scaled = alpha;
    }

    left_outer = pos_x + 0x6C0;
    left_inner = pos_x + 0x6E0;
    right_inner = pos_x + width + 0x6E0;
    right_outer = pos_x + width + 0x700;
    top_outer = pos_y + 0x790;
    top_inner = pos_y + 0x7A0;
    bottom_inner = pos_y + height + 0x7A0;
    bottom_outer = pos_y + height + 0x7B0;

    ring_draw_shaded_quad(pos_x + 2, pos_y + 2, width + 0x3C, height + 0x1C, backdrop_scaled / 2);
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = alpha % 1000;

    ring_upload_menu_texture(0x14, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    item_draw_ui_quad(rgba, coords, 0x400788055530A640ULL, tex_uv,
                      left_outer * 16, top_outer * 16, left_inner * 16, top_inner * 16);
    item_draw_ui_quad(rgba, coords, 0x400788055530A640ULL, tex_uv,
                      right_outer * 16, top_outer * 16, right_inner * 16, top_inner * 16);
    item_draw_ui_quad(rgba, coords, 0x400788055530A640ULL, tex_uv,
                      left_outer * 16, bottom_outer * 16, left_inner * 16, bottom_inner * 16);
    item_draw_ui_quad(rgba, coords, 0x400788055530A640ULL, tex_uv,
                      right_outer * 16, bottom_outer * 16, right_inner * 16, bottom_inner * 16);

    ring_upload_menu_texture(0x15, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        s32 edge_y0 = (i == 0) ? (top_outer * 16) : (bottom_outer * 16);
        s32 edge_y1 = (i == 0) ? (top_inner * 16) : (bottom_inner * 16);

        item_draw_ui_quad(rgba, coords, 0x400788055530A640ULL, tex_uv,
                          left_inner * 16, edge_y0, right_inner * 16, edge_y1);
    }

    ring_upload_menu_texture(0x16, 0, 0);
    for (i = 0; i < 2; i++) {
        s32 edge_x0 = (i == 0) ? (left_outer * 16) : (right_outer * 16);
        s32 edge_x1 = (i == 0) ? (left_inner * 16) : (right_inner * 16);

        item_draw_ui_quad(rgba, coords, 0x400788055530A640ULL, tex_uv,
                          edge_x0, top_inner * 16, edge_x1, bottom_inner * 16);
    }
}

void item_update_and_draw_cursor(void) {
    const f32 uv_steps[8] = { 0.0f, 0.125f, 0.25f, 0.375f, 0.5f, 0.625f, 0.75f, 0.875f };
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 anim_frame;
    s32 row;
    s32 col;
    f32 u_base;
    f32 v_base;

    if (item_cursor_interp.duration != 0) {
        item_cursor_interp.step += 1;
        item_act_g_interp_point(&item_cursor_interp);
        item_cursor_pos_x = item_cursor_interp.cur_x;
        item_cursor_pos_y = item_cursor_interp.cur_y;
        if (item_cursor_interp.step >= item_cursor_interp.duration) {
            item_cursor_interp.step = 0;
            item_cursor_interp.duration = 0;
        }
    }

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    rgba[0] = 0x88;
    rgba[1] = 0x88;
    rgba[2] = 0x88;
    rgba[3] = 0x80;

    ring_upload_menu_texture(7, 0, 0);
    anim_frame = item_ring_craft_frame_count % 64;
    row = anim_frame / 8;
    col = anim_frame - row * 8;
    u_base = uv_steps[col];
    v_base = uv_steps[row];

    tex_uv[0] = u_base;
    tex_uv[1] = v_base;
    tex_uv[2] = u_base + 0.1249f;
    tex_uv[3] = v_base + 0.1249f;
    item_draw_ui_quad(rgba, coords, 0x4007880621312640ULL, tex_uv,
                      (item_cursor_pos_x + 0x6C0) * 16, (item_cursor_pos_y + 0x790) * 16,
                      (item_cursor_pos_x + 0x6E0) * 16, (item_cursor_pos_y + 0x7A0) * 16);

    item_cursor_target_x = item_cursor_pos_x;
    item_cursor_target_y = item_cursor_pos_y;
}

void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style) {
    s32 coords[2][4];
    s32 rgba[4];

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    rgba[0] = alpha;
    rgba[1] = alpha;
    rgba[2] = alpha;
    rgba[3] = 0x80;

    ring_upload_menu_texture((style != 0) ? 4 : 6, 0, 0);
    item_draw_three_slice_bar(rgba, coords, pos_x, pos_y, width);
}

void item_draw_gem_slot_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style) {
    s32 coords[2][4];
    s32 rgba[4];
    s32 tex_id;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = alpha;

    if (style == 0) {
        tex_id = 4;
    } else if (style == 1) {
        tex_id = 0x27;
    } else {
        tex_id = 0x28;
    }

    ring_upload_menu_texture(tex_id, 0, 0);
    item_draw_three_slice_bar(rgba, coords, pos_x, pos_y, width);
}
