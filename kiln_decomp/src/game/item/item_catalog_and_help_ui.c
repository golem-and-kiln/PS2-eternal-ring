/* Menu help overlay, catalog entry summary panel, scroll arrows, and gem cost tallies. */
#include "common.h"
#include "eeregs.h"
#include "item/item_catalog_and_help_ui.h"
#include <stdint.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#include <string.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static void item_draw_catalog_quad(s32 *rgba, u64 prim, f32 *tex_uv,
                                   s32 left, s32 top, s32 right, s32 bottom) {
    s32 coords[2][4];

    coords[0][0] = left;
    coords[0][1] = top;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][0] = right;
    coords[1][1] = bottom;
    coords[1][2] = 0;
    coords[1][3] = 0;
    item_gfx_draw_sprite_quad(rgba, coords, prim, tex_uv, 0x302B4000U, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void item_update_menu_help_overlay(void) {
    s32 rgba[4];
    f32 tex_uv[4];
    s32 row_y;

    if (ring_menu_work.pending_slot != -1) {
        if (ring_menu_work.overlay_timer < 0x10) {
            ring_menu_work.overlay_timer++;
        } else {
            ring_menu_work.overlay_timer = 0x10;
        }
    } else {
        if (ring_menu_work.overlay_timer > 0) {
            ring_menu_work.overlay_timer--;
        } else {
            ring_menu_work.overlay_timer = 0;
        }
    }

    if (ring_menu_work.overlay_timer != 0) {
        gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
        rgba[0] = 0x60;
        rgba[1] = 0x60;
        rgba[2] = 0x60;
        rgba[3] = ring_menu_work.overlay_timer * 8;
        ring_upload_menu_texture(0x17, 0, 0);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        item_draw_catalog_quad(rgba, 0x400788051930A640ULL, tex_uv,
                               0x8800, 0x85C0, 0x8C00, 0x8640);
    }

    if (ring_menu_work.pending_slot != -1 && ring_menu_work.help_state == 0) {
        if ((pad_buttons_held.raw & PAD_TRIANGLE) != 0 && (pad_buttons_pressed & PAD_TRIANGLE) != 0) {
            ring_menu_work.help_timer = 0;
            ring_menu_work.help_state = 1;
        }
    }

    if (ring_menu_work.help_state != 0) {
        ring_draw_shaded_quad(0, 0, 0x280, 0xE0, ring_menu_work.help_timer * 6);
        item_draw_menu_window(0x50, 0x28, 0x1A0, 0x70, (ring_menu_work.help_timer * 0x10) + 0x3E8);
        if (ring_menu_work.help_timer == 8) {
            item_draw_font_text_blend(0x60, 0x2E, item_help_title_controls);
            item_draw_font_text_blend(0x60, 0x40, item_help_title_status);
            for (row_y = 0x58; row_y <= 0x88; row_y += 0x0C) {
                item_draw_font_text_blend(0x60, row_y, item_help_body_placeholder);
            }
        }
        if (ring_menu_work.help_state == 1 && ring_menu_work.help_timer == 8 &&
            (pad_buttons_held.raw & PAD_TRIANGLE) != 0 && (pad_buttons_pressed & PAD_TRIANGLE) != 0) {
            ring_menu_work.help_state = 2;
        }
        if (ring_menu_work.help_state == 1) {
            if (ring_menu_work.help_timer < 8) {
                ring_menu_work.help_timer++;
            } else {
                ring_menu_work.help_timer = 8;
            }
        }
        if (ring_menu_work.help_state == 2) {
            if (ring_menu_work.help_timer > 0) {
                ring_menu_work.help_timer--;
            } else {
                ring_menu_work.help_timer = 0;
            }
        }
        if (ring_menu_work.help_state == 2 && ring_menu_work.help_timer == 0) {
            ring_menu_work.help_state = 0;
        }
    }
}

void item_draw_catalog_entry_summary(s32 category, s32 item_id, s32 pos_x, s32 pos_y, s32 show_window) {
    char digit_strs[16][4];
    char text_buf[0x50];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 desc_id;

    memcpy(digit_strs, item_catalog_digit_table, sizeof(digit_strs));
    if (show_window == 1) {
        item_draw_menu_window(pos_x, pos_y, 0xC0, 0x30, 0x80);
    }
    if (item_id == 0) {
        return;
    }

    desc_id = 0;
    switch (category) {
    case 0:
        desc_id = item_id + 0x44C;
        break;
    case 1:
        desc_id = (item_id == 0x7F) ? 0x64 : (item_id + 0x64);
        break;
    case 2:
        desc_id = item_id + 0x3E8;
        break;
    case 3:
        desc_id = item_id + 0x384;
        break;
    }

    if (item_act_g_poll_cd_read() == desc_id) {
        gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
        rgba[0] = 0x80;
        rgba[1] = 0x80;
        rgba[2] = 0x80;
        rgba[3] = 0x80;
        ring_upload_64x64_texture(0, ring_menu_buffer->desc_buf);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        item_draw_catalog_quad(rgba, 0x4007880598006640ULL, tex_uv,
                               (pos_x + 0x6C8) * 16, (pos_y + 0x794) * 16,
                               (pos_x + 0x708) * 16, (pos_y + 0x7B4) * 16);
    }

    switch (category) {
    case 0:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x10,
                                   (s32)(uintptr_t)item_info_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x0B, pos_y + 0x28,
                                   (s32)(uintptr_t)item_info_table[item_id].desc, 0x555);
        break;
    case 1:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x10,
                                   (s32)(uintptr_t)spell_entry_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x0B, pos_y + 0x28,
                                   (s32)(uintptr_t)spell_entry_table[item_id].desc, 0x555);
        if (show_window != 0xFF) {
            ItemCatalogSpellEntry *spell = &spell_entry_table[item_id];

            if (spell->mp_cost < 0x64) {
                s32 tens = spell->mp_cost / 10;
                s32 ones = spell->mp_cost % 10;

                if (spell->no_mp_cost == 0) {
                    sprintf(text_buf, "_665MP Used: %s%s",
                            digit_strs[(tens != 0) ? tens : 10], digit_strs[ones]);
                    item_act_h_draw_text_fmt_b(pos_x + 0x50, pos_y + 0x40,
                                               (s32)(uintptr_t)text_buf, 0);
                }
            } else {
                sprintf(text_buf, "_665MP Used: --");
                item_act_h_draw_text_fmt_b(pos_x + 0x50, pos_y + 0x40,
                                           (s32)(uintptr_t)text_buf, 0);
            }
        }
        break;
    case 2:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x10,
                                   (s32)(uintptr_t)magic_info_table[item_id].name, 0x774);
        {
            s8 level = magic_info_table[item_id].level;

            sprintf(text_buf, "_665Level: %s", digit_strs[(level < 0) ? 0 : level]);
            item_act_h_draw_text_fmt_b(pos_x + 0x50, pos_y + 0x40,
                                       (s32)(uintptr_t)text_buf, 0);
        }
        break;
    case 3:
        item_act_h_draw_text_fmt_c(pos_x + 0x50, pos_y + 0x10,
                                   (s32)(uintptr_t)ring_info_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 0x0B, pos_y + 0x28,
                                   (s32)(uintptr_t)ring_info_table[item_id].desc, 0x555);
        break;
    }
}

void item_draw_scroll_arrow(s32 pos_x, s32 pos_y, s32 is_down) {
    ItemCatalogInterp interp;
    s32 rgba[4];
    f32 tex_uv[4];
    s32 phase;
    s32 alpha_step;

    interp.start_x = 0;
    interp.start_y = 0;
    interp.end_x = 0;
    interp.end_y = 0x0C;
    interp.step = (ring_menu_work.frame_count % 24) + 1;
    interp.duration = 24;
    item_act_g_interp_point(&interp);

    phase = ring_menu_work.frame_count % 24;
    alpha_step = (phase < 0x0C) ? phase : (0x18 - phase);

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = (alpha_step * 8) + 0x20;
    ring_upload_menu_texture(0x13, 0, 0);

    if (is_down == 0) {
        tex_uv[0] = 0.5f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.875f;
        tex_uv[3] = 0.75f;
    } else {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.375f;
        tex_uv[3] = 0.75f;
    }
    item_draw_catalog_quad(rgba, 0x4007880559306640ULL, tex_uv,
                           (pos_x + 0x6C0) * 16, (pos_y + 0x790) * 16,
                           (pos_x + 0x6D8) * 16, (pos_y + 0x79C) * 16);
}

void item_calc_gem_cost_needed(void) {
    s32 i;

    item_shop_gems_needed = 0;
    for (i = 0; i < ring_menu_buffer->menu_item_count; i++) {
        item_shop_gems_needed += ring_menu_buffer->item_costs[i] * ring_menu_buffer->flags[i];
    }
}

void item_calc_gem_selected_count(void) {
    s32 i;

    item_shop_gems_selected = 0;
    for (i = 0; i < ring_menu_buffer->menu_item_count; i++) {
        item_shop_gems_selected += ring_menu_buffer->flags[i];
    }
}
