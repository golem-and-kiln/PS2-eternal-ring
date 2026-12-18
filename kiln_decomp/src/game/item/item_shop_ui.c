/* Gem shop menu state machine, prompt box UI, button repeat polling, and 3D SE spatial math. */
#include "common.h"
#include "eeregs.h"
#include "item/item_shop_ui.h"
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static void item_draw_gem_counter_row(s32 pos_y, const char *label, s32 count, char *num_buf) {
    item_act_h_draw_text_fmt_b(0x198, pos_y, (s32)(s64)label, 0);
    sprintf(num_buf, item_shop_fmt_gem_count, count);
    item_draw_small_font_text(0x21C, pos_y, num_buf, 0, 0x100);
}

static void item_draw_gem_status_window(s32 show_selected, s32 owned, s32 needed, s32 selected, char *num_buf) {
    item_draw_menu_window(0x180, 8, 0xA0, 8, 0x80);
    item_draw_gem_counter_row(0x10, "Gems Owned    :", owned, num_buf);
    item_draw_gem_counter_row(0x18, "Gems Needed   :", needed, num_buf);
    if (show_selected != 0) {
        item_draw_gem_counter_row(0x20, "Gems Selected :", selected, num_buf);
    }
}

static void item_configure_shop_list_menu(s32 item_count, s32 flags, s32 reset_rect) {
    ring_menu_buffer->list_menu.prev_selected = 0x3E7;
    ring_menu_buffer->list_menu.item_count = (u16)item_count;
    if (reset_rect != 0) {
        ring_menu_buffer->list_menu.pos_x = 0x20;
        ring_menu_buffer->list_menu.pos_y = 0x60;
        ring_menu_buffer->list_menu.width = 0x200;
        ring_menu_buffer->list_menu.height = 0x44;
        ring_menu_buffer->list_menu.page_rows = 5;
    }
    ring_menu_buffer->list_menu.icon_id = 1;
    ring_menu_buffer->list_menu.flags = flags;
    ring_menu_buffer->list_menu.selected = 0;
    item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
}

static void item_draw_prompt_box_quad(s32 *rgba, s32 (*coords)[4], f32 *tex_uv, s32 x0, s32 y0, s32 x1, s32 y1) {
    coords[0][0] = x0 * 16;
    coords[0][1] = y0 * 16;
    coords[1][0] = x1 * 16;
    coords[1][1] = y1 * 16;
    item_gfx_draw_sprite_quad(rgba, coords, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

s32 item_step_gem_shop_menu(void) {
    char num_buf[0x40];
    s32 frame_mod;
    s32 pulse_half;
    s32 pulse_alpha;
    s32 menu_choice;
    s32 selected;
    s32 slot_idx;
    s32 entry_type;
    s32 i;

    frame_mod = ring_menu_work.frame_count % 0x20;
    pulse_half = (frame_mod < 0x10) ? frame_mod : (0x20 - frame_mod);
    pulse_alpha = pulse_half * 4 + 0x40;

    switch (item_tex_state->state) {
    case 0:
        item_calc_gem_cost_needed();
        if (item_shop_gems_needed != 0) {
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
        }
        item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        item_act_a_draw_item_icon(4, 4, 0x1A0, 0xCA);

        if (item_shop_gems_needed == 0) {
            ring_menu_buffer->list_menu.flags |= 8;
        } else {
            ring_menu_buffer->list_menu.flags &= ~8U;
        }

        menu_choice = item_step_list_menu(&ring_menu_buffer->list_menu);
        if (menu_choice == 9) {
            ring_clear_menu_selection();
            ring_menu_work.result = -1;
        }
        if (menu_choice == 2) {
            ring_clear_menu_selection();
            for (i = 0x3F; i >= 0; i--) {
                item_shop_cart_slots[i].active = 0;
            }
            for (i = 0; i < ring_menu_buffer->list_menu.item_count; i++) {
                item_shop_cart_slots[i] = shop_inventory_slots[item_shop_active_index][i];
                item_shop_cart_slots[i].selected_qty = (s8)ring_menu_buffer->flags[i];
            }
            ring_build_magic_menu_entries();
            item_configure_shop_list_menu(ring_menu_entry_count, 0x20C, FALSE);
            item_tex_state->state += 1;
        }

        item_draw_menu_window(0x20, 0x40, 0x200, 0, 0x80);
        selected = ring_menu_buffer->list_menu.selected;
        entry_type = (s8)ring_menu_buffer->entry_types[selected];
        slot_idx = (s8)ring_menu_buffer->slot_indices[selected];
        if (entry_type == 0) {
            item_act_h_draw_text_fmt_a(0x38, 0x44, (s32)(s64)(item_info_table + (slot_idx << 7) + 4), 0);
            item_act_h_draw_text_fmt_b(0x50, 0x52, (s32)(s64)"_773Type: Item", 0);
            item_act_h_draw_text_fmt_c(0x140, 0x48, (s32)(s64)(item_info_table + (slot_idx << 7) + 0x18), 0x555);
        }
        entry_type = (s8)ring_menu_buffer->entry_types[selected];
        if (entry_type == 1) {
            item_act_h_draw_text_fmt_a(0x38, 0x44, (s32)(s64)(ring_info_table + (slot_idx << 8) + 0x3C), 0);
            item_act_h_draw_text_fmt_b(0x50, 0x52, (s32)(s64)"_773Type: Weapon", 0);
            item_act_h_draw_text_fmt_c(0x140, 0x48, (s32)(s64)(ring_info_table + (slot_idx << 8) + 0x50), 0x555);
        }
        item_draw_gem_status_window(FALSE, item_shop_gems_owned, item_shop_gems_needed, 0, num_buf);
        break;

    case 1:
        if (item_shop_gems_needed == item_shop_gems_selected) {
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
        }
        item_act_a_draw_item_icon(0, 9, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        item_act_a_draw_item_icon(4, 4, 0x1A0, 0xCA);

        item_calc_gem_selected_count();
        menu_choice = item_step_list_menu(&ring_menu_buffer->list_menu);
        item_draw_gem_status_window(TRUE, item_shop_gems_owned, item_shop_gems_needed, item_shop_gems_selected, num_buf);

        if (menu_choice == 4 && item_shop_gems_needed == item_shop_gems_selected) {
            item_tex_state->confirm_choice = 0;
            ring_menu_buffer->list_menu.flags |= 0x10;
            item_tex_state->state += 1;
        }
        if (menu_choice == 9) {
            ring_build_shop_list(item_shop_active_index);
            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->flags[i] = (u8)item_shop_cart_slots[i].selected_qty;
            }
            item_configure_shop_list_menu(ring_menu_entry_count, 0x104, FALSE);
            item_tex_state->state = 0;
        }
        break;

    case 2:
        item_act_a_draw_item_icon(0, 0, 0x80, 0xCA);
        item_act_a_draw_item_icon(1, 1, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        item_step_list_menu(&ring_menu_buffer->list_menu);
        item_draw_gem_status_window(TRUE, item_shop_gems_owned, item_shop_gems_needed, item_shop_gems_selected, num_buf);

        ring_draw_shaded_quad(0xAA, 0x4A, 0x12C, 0x34, 0xF0);
        item_draw_menu_window(0xA8, 0x48, 0xF0, 0x18, 0x80);
        item_draw_font_text_blend(0xE4, 0x4E, "_883Is this okay?");
        effect_draw_solid_rect(0xF8, item_tex_state->confirm_choice * 0xE + 0x5E, 0x98, 0xC, 0x202080, pulse_alpha);
        item_draw_font_text_blend(0x120, 0x5E, (item_tex_state->confirm_choice == 0) ? item_shop_label_yes : item_shop_label_yes_dim);
        item_draw_font_text_blend(0x120, 0x6C, (item_tex_state->confirm_choice == 1) ? item_shop_label_no : item_shop_label_no_dim);

        if ((((pad_buttons_held.raw & PAD_UP) != 0U) && ((pad_buttons_pressed & PAD_UP) != 0)) ||
            (((pad_buttons_held.raw & PAD_DOWN) != 0U) && ((pad_buttons_pressed & PAD_DOWN) != 0))) {
            item_act_g_play_cancel_sfx(3);
            item_tex_state->confirm_choice = (item_tex_state->confirm_choice == 0);
        } else if (((pad_buttons_held.raw & PAD_CROSS) != 0U) && ((pad_buttons_pressed & PAD_CROSS) != 0)) {
            item_act_g_play_cancel_sfx(1);
            if (item_tex_state->confirm_choice == 1) {
                item_tex_state->state = 0xA;
            } else {
                item_tex_state->confirm_choice = 0;
                item_tex_state->state += 1;
            }
        } else if (((pad_buttons_held.raw & PAD_CIRCLE) != 0U) && ((pad_buttons_pressed & PAD_CIRCLE) != 0)) {
            item_tex_state->state = 0xA;
        }
        break;

    case 3:
        if ((ring_menu_work.frame_count % 3) == 0) {
            item_tex_state->confirm_choice += 1;
            if ((item_tex_state->confirm_choice % 6) == 0) {
                item_act_g_play_cancel_sfx(4);
            }
        }
        item_draw_gem_status_window(FALSE, item_shop_gems_owned - item_tex_state->confirm_choice,
                                    item_shop_gems_needed - item_tex_state->confirm_choice, 0, num_buf);
        if (item_tex_state->confirm_choice == item_shop_gems_needed) {
            item_tex_state->state = 0xA;
            for (i = 0; i < 0x40; i++) {
                s32 magic_id = (s8)ring_menu_buffer->slot_indices[i];

                magic_level_table[magic_id] -= ring_menu_buffer->flags[i];
            }
            for (i = 0; i < 0x40; i++) {
                s32 qty = item_shop_cart_slots[i].selected_qty;

                if (qty != 0) {
                    if (item_shop_cart_slots[i].kind == 0) {
                        player_render_work.shop_purchase_count += qty;
                        item_icon_flags[item_shop_cart_slots[i].item_id] += (u8)qty;
                    }
                    if (item_shop_cart_slots[i].kind == 1) {
                        ring_icon_flags[item_shop_cart_slots[i].item_id] += (u8)qty;
                        player_render_work.shop_purchase_count += qty;
                    }
                }
            }
        }
        break;

    case 10:
        item_shop_gems_owned = 0;
        for (i = 0; i < 0x40; i++) {
            item_shop_gems_owned += (s8)magic_level_table[i];
        }
        item_draw_gem_status_window(FALSE, item_shop_gems_owned, 0, 0, num_buf);
        item_act_g_play_cancel_sfx(2);
        ring_build_shop_list(item_shop_active_index);
        item_configure_shop_list_menu(ring_menu_entry_count, 0x104, TRUE);
        item_tex_state->state = 0;
        break;

    default:
        break;
    }

    ring_menu_work.frame_count += 1;
    return ring_menu_work.result;
}

void ui_draw_prompt_box(s32 pos_x, s32 pos_y, s32 depth_z, s32 width, s32 height, s32 alpha) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 left;
    s32 left_inner;
    s32 right;
    s32 right_inner;
    s32 top;
    s32 top_inner;
    s32 bottom;
    s32 bottom_inner;
    s32 i;

    coords[0][2] = depth_z;
    coords[0][3] = 0;
    coords[1][2] = depth_z;
    coords[1][3] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = alpha % 1000;

    left = pos_x + 0x6C0;
    left_inner = pos_x + 0x6E0;
    right = pos_x + width + 0x700;
    right_inner = right - 0x20;
    top = pos_y + 0x790;
    top_inner = pos_y + 0x7A0;
    bottom = pos_y + height + 0x7B0;
    bottom_inner = bottom - 0x10;

    ring_upload_menu_texture(0x14, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    item_draw_prompt_box_quad(rgba, coords, tex_uv, left, top, left_inner, top_inner);
    item_draw_prompt_box_quad(rgba, coords, tex_uv, right, top, right_inner, top_inner);
    item_draw_prompt_box_quad(rgba, coords, tex_uv, left, bottom, left_inner, bottom_inner);
    item_draw_prompt_box_quad(rgba, coords, tex_uv, right, bottom, right_inner, bottom_inner);

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    ring_upload_menu_texture(0x15, 0, 0);
    for (i = 0; i < 2; i++) {
        item_draw_prompt_box_quad(rgba, coords, tex_uv, left_inner, (i == 0) ? top : bottom, right_inner,
                                  (i == 0) ? top_inner : bottom_inner);
    }

    ring_upload_menu_texture(0x16, 0, 0);
    for (i = 0; i < 2; i++) {
        item_draw_prompt_box_quad(rgba, coords, tex_uv, (i == 0) ? left : right, top_inner,
                                  (i == 0) ? left_inner : right_inner, bottom_inner);
    }
}

s32 item_poll_menu_repeat_input(s32 repeat_interval) {
    static const u32 repeat_buttons[6] = {PAD_LEFT, PAD_RIGHT, PAD_UP, PAD_DOWN, PAD_R1, PAD_L1};
    u32 held;
    s32 result;
    s32 i;

    held = pad_buttons_held.raw;
    result = 0;
    if ((held & (PAD_DIRECTIONS | PAD_L1 | PAD_R1)) != 0U) {
        item_pad_repeat_timer += 1;
    } else {
        item_pad_repeat_timer = 0;
    }

    if (item_pad_repeat_timer > 0x1E) {
        for (i = 0; i < 6; i++) {
            if ((held & repeat_buttons[i]) != 0U) {
                result = repeat_buttons[i];
            }
        }
        if (result != 0) {
            item_pad_repeat_timer = 0x1E - repeat_interval;
        }
    }

    for (i = 0; i < 6; i++) {
        if ((held & repeat_buttons[i]) != 0U && (pad_buttons_pressed & (s32)repeat_buttons[i]) != 0) {
            result = repeat_buttons[i];
        }
    }
    return result;
}

s32 item_calc_se_spatial_params(f32 *listener_pos, f32 *source_pos, f32 max_range, s32 base_volume,
                                ItemSeSpatialOutput *out_spatial) {
    s32 range_i;
    s32 dist_i;
    s32 target_deg;
    s32 cam_deg;
    s32 rel_deg;
    s32 abs_deg;
    s32 bend;
    s32 pan;
    s32 volume;
    s32 span;

    range_i = (s32)max_range;
    dist_i = (s32)Vec_Distance3D(listener_pos, source_pos);
    target_deg = (s32)(Vec_AngleXZ(listener_pos, source_pos) * RAD_TO_DEG);
    cam_deg = (s32)(game_camera.rot[1] * RAD_TO_DEG);

    if (target_deg < 0) {
        target_deg += 360;
    }
    if (cam_deg < 0) {
        cam_deg += 360;
    }
    rel_deg = cam_deg - target_deg;
    if (rel_deg < 0) {
        rel_deg += 360;
    }
    if (rel_deg >= 181) {
        rel_deg -= 360;
    }

    abs_deg = (rel_deg >= 0) ? rel_deg : -rel_deg;
    bend = 0;
    if (abs_deg >= 81) {
        bend = (abs_deg - 80) * -12;
    }

    if (rel_deg >= 91) {
        rel_deg = 180 - rel_deg;
    }
    if (rel_deg < -90) {
        rel_deg = -180 - rel_deg;
    }
    pan = ((90 - rel_deg) * 127) / 180;

    volume = base_volume;
    if (range_i >= 201) {
        if (dist_i >= range_i) {
            volume = 0;
        } else if (dist_i >= 200) {
            span = range_i - 200;
            if (span == 0) {
                span = 1;
            }
            volume = base_volume - (base_volume * (dist_i - 200)) / span;
            if (volume < 0) {
                volume = 0;
            }
        }
    }

    out_spatial->volume = volume;
    out_spatial->pan = pan;
    out_spatial->bend = bend;
    return volume;
}
