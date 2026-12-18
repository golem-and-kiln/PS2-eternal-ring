/* Scrollable list menu stepping, charge meter bar, ring detail panel, and element attribute row rendering. */
#include "common.h"
#include "eeregs.h"
#include "item/item_list_and_detail_ui.h"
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

static void item_wait_gif_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

s16 item_step_list_menu(ItemListDetailMenu *menu) {
    char text_buf[0x40];
    char label_buf[0x60];
    s32 changed;
    s32 header_y_off;
    s32 arrow_x;
    s32 row;
    s32 row_y;
    s32 text_x_off;
    s32 shade;
    s32 gems_avail;
    s32 color_idx;
    s8 qty;
    s32 scroll_diff;
    s32 entry_slot;
    s32 i;

    if (menu->state == 3) {
        return (s16)menu->result;
    }
    if (menu->state == 0) {
        menu->step += 1;
        item_draw_menu_window(menu->pos_x, menu->pos_y, menu->width, (menu->height * menu->step) / 8, 0x80);
        if (menu->step >= 8) {
            menu->state = 1;
        }
        return 0;
    }
    if (menu->state == 2) {
        menu->step -= 1;
        item_draw_menu_window(menu->pos_x, menu->pos_y, menu->width, (menu->height * menu->step) / 8, 0x80);
        if (menu->step == 0) {
            menu->state = 3;
            if (menu->result == 0) {
                menu->result = -1;
            }
        }
        return 0;
    }

    item_draw_menu_window(menu->pos_x, menu->pos_y, menu->width, menu->height, 0x80);
    header_y_off = ((menu->flags & (0x100 | 0x200)) != 0) ? 0x14 : 9;

    if (menu->flags & 0x100) {
        item_calc_gem_cost_needed();
        item_act_h_draw_text_fmt_b(0x150, menu->pos_y + 6,
                                   (s32)(s64)"_777  Gems Needed        QTY_666(Owned)", 0);
    }
    if (menu->flags & 0x200) {
        item_calc_gem_selected_count();
        item_act_h_draw_text_fmt_b(0x150, menu->pos_y + 6,
                                   (s32)(s64)"_777      Level          QTY_666(Owned)", 0);
    }
    if (menu->item_count != 0) {
        effect_draw_solid_rect(menu->pos_x + 8,
                            menu->pos_y + header_y_off + ((menu->selected - menu->scroll) * 0xE),
                            menu->width + 0x30, 0xC, 0x202080, 0x68);
    }

    changed = 0;
    arrow_x = (menu->pos_x + ((menu->width + 0x40) / 2)) - 0x10;
    if (menu->scroll != 0) {
        item_draw_scroll_arrow(arrow_x, menu->pos_y - 8, 0);
    }
    if ((menu->item_count - 1) >= (menu->scroll + menu->page_rows)) {
        item_draw_scroll_arrow(arrow_x, menu->pos_y + menu->height + 0x1C, 1);
    }

    row = menu->scroll;
    row_y = 0;
    while (row < (menu->scroll + menu->page_rows) && row < menu->item_count) {
        text_x_off = (menu->flags & 4) ? 0x38 : 0x10;
        if (menu->flags & 4) {
            shade = (row == menu->selected) ? 0x80 : 0x30;
            if (menu->flags & 0x100) {
                effect_draw_wide_badge_tile(menu->pos_x + 0x10, menu->pos_y + header_y_off + row_y,
                                            menu->entry_types[row] * 3, menu->categories[row], shade);
            } else {
                effect_draw_wide_badge_tile(menu->pos_x + 0x10, menu->pos_y + header_y_off + row_y,
                                            menu->icon_id, menu->item_icons[row], shade);
            }
        }

        if (row == 0 && (menu->flags & 1) != 0) {
            item_draw_font_text_blend(menu->pos_x + text_x_off, menu->pos_y + header_y_off + row_y,
                         "_347-- Unequipped --");
        } else if (menu->flags & 0x100) {
            gems_avail = item_shop_gems_owned - item_shop_gems_needed;
            sprintf(text_buf, "~   %3d     %3d (%3d)",
                    menu->item_costs[row], menu->selected_qtys[row], menu->item_values[row]);
            color_idx = (gems_avail >= menu->item_costs[row]) ? (row != menu->selected) : 2;
            item_draw_small_font_text(menu->pos_x + text_x_off + 0xF0,
                                      menu->pos_y + header_y_off + row_y + 2,
                                      text_buf, color_idx, 0x100);
            if (gems_avail < menu->item_costs[row]) {
                sprintf(label_buf, item_detail_fmt_dim_name, menu->names[row]);
            } else {
                sprintf(label_buf, item_detail_fmt_name, menu->names[row]);
            }
            item_act_h_draw_text_fmt_a(menu->pos_x + text_x_off, menu->pos_y + header_y_off + row_y,
                                       (s32)(s64)label_buf, 0);
        } else if (menu->flags & 0x200) {
            sprintf(text_buf, "~   %3d     %3d (%3d)",
                    menu->item_costs[row], menu->selected_qtys[row], menu->item_values[row]);
            item_draw_small_font_text(menu->pos_x + text_x_off + 0xF0,
                                      menu->pos_y + header_y_off + row_y + 2,
                                      text_buf, row != menu->selected, 0x100);
            item_act_h_draw_text_fmt_a(menu->pos_x + text_x_off, menu->pos_y + header_y_off + row_y,
                                       (s32)(s64)menu->names[row], 0);
        } else {
            item_act_h_draw_text_fmt_a(menu->pos_x + text_x_off, menu->pos_y + header_y_off + row_y,
                                       (s32)(s64)menu->names[row], 0);
            sprintf(text_buf, sound_fmt_stat_val, menu->item_values[row]);
            item_draw_small_font_text((menu->pos_x + text_x_off + menu->width) - 0x30,
                                      menu->pos_y + header_y_off + row_y + 2,
                                      text_buf, row != menu->selected, 0x100);
            if (menu->flags & 0x400) {
                sprintf(text_buf, "_773(%s)",
                        item_magic_level_labels[magic_info_table[(u8)menu->categories[row]].level]);
                item_act_h_draw_text_fmt_b(menu->pos_x + text_x_off + 0xC8,
                                           menu->pos_y + header_y_off + row_y + 2,
                                           (s32)(s64)text_buf, 0);
            }
        }
        row += 1;
        row_y += 0xE;
    }

    if (menu->item_count == 0) {
        item_draw_font_text_blend((menu->pos_x - 0x1E) + ((menu->width + 0x40) / 2),
                     menu->pos_y + header_y_off + ((menu->page_rows / 2) * 0xE),
                     "_733Empty");
    }

    if (!(menu->flags & 0x10)) {
        if ((pad_buttons_held.raw & 0x4000) != 0 && (pad_buttons_pressed & 0x4000) != 0 &&
            menu->item_count != 0) {
            item_act_g_play_cancel_sfx(1);
            if (menu->flags & 8) {
                changed = 4;
            } else {
                menu->state = 2;
                menu->step = 8;
                menu->result = 2;
            }
        } else if ((pad_buttons_held.raw & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
            item_act_g_play_cancel_sfx(2);
            menu->step = 8;
            menu->result = 9;
            menu->state = 2;
            return 0;
        } else if ((pad_buttons_held.raw & 0x1000) != 0 && (pad_buttons_pressed & 0x1000) != 0 &&
                   menu->item_count != 0) {
            changed = (menu->flags & 0x40) ? 5 : 0;
        } else if ((pad_buttons_held.raw & 1) != 0 && (pad_buttons_pressed & 1) != 0) {
            if (menu->item_count != 0) {
                changed = (menu->flags & 0x80) ? 6 : 0;
            }
        } else if (menu->item_count != 0) {
            switch (item_poll_menu_repeat_input(4)) {
            case 0x10:
                if (menu->selected == 0) {
                    menu->selected = menu->item_count - 1;
                } else {
                    menu->selected -= 1;
                }
                item_act_g_play_cancel_sfx(3);
                break;

            case 0x40:
                if (menu->selected != (menu->item_count - 1)) {
                    menu->selected += 1;
                } else {
                    menu->selected = 0;
                }
                item_act_g_play_cancel_sfx(3);
                break;

            case 0x20:
                if (menu->flags & 0x100) {
                    item_act_g_play_cancel_sfx(3);
                    if ((item_shop_gems_owned - item_shop_gems_needed) >= menu->item_costs[menu->selected]) {
                        qty = menu->selected_qtys[menu->selected];
                        if (qty < 99 && (menu->item_values[menu->selected] + qty) < 99) {
                            menu->selected_qtys[menu->selected] = qty + 1;
                            item_calc_gem_cost_needed();
                        }
                    }
                }
                if (menu->flags & 0x200) {
                    item_act_g_play_cancel_sfx(3);
                    qty = menu->selected_qtys[menu->selected];
                    if (qty < menu->item_values[menu->selected] &&
                        item_shop_gems_selected < item_shop_gems_needed) {
                        menu->selected_qtys[menu->selected] = qty + 1;
                        item_calc_gem_selected_count();
                    }
                }
                break;

            case 0x80:
                if (menu->flags & 0x100) {
                    item_act_g_play_cancel_sfx(3);
                    if (menu->selected_qtys[menu->selected] != 0) {
                        menu->selected_qtys[menu->selected] -= 1;
                        item_calc_gem_cost_needed();
                    }
                }
                if (menu->flags & 0x200) {
                    item_act_g_play_cancel_sfx(3);
                    if (menu->selected_qtys[menu->selected] != 0) {
                        menu->selected_qtys[menu->selected] -= 1;
                        item_calc_gem_selected_count();
                    }
                }
                break;

            default:
                break;
            }
        }
    }

    scroll_diff = menu->selected - menu->scroll;
    if (scroll_diff == 0) {
        if (menu->scroll > 0) {
            menu->scroll -= 1;
        }
    } else if (scroll_diff == (menu->page_rows - 1)) {
        if ((menu->item_count - 1) >= (menu->selected + 1)) {
            menu->scroll += 1;
        }
    } else if (menu->selected == 0) {
        menu->scroll = 0;
    } else if (menu->selected == (menu->item_count - 1)) {
        menu->scroll = (menu->selected + 1) - menu->page_rows;
        if (menu->scroll < 0) {
            menu->scroll = 0;
        }
    }

    if (menu->selected != menu->prev_selected) {
        if (menu->item_count != 0) {
            item_act_a_set_cursor_target(menu->pos_x - 0x10,
                                         menu->pos_y + ((menu->selected - menu->scroll) * 0xE) + 8,
                                         (menu->prev_selected == 0x3E7) ? 0x10 : 4);
        }
        changed = 1;
    }
    menu->prev_selected = menu->selected;

    if (menu->flags & 2) {
        for (i = 0; i < 8; i++) {
            ring_menu_buffer->preview_stats[i] = game_work_state.base_elem_levels[i];
        }
        for (i = 0; i < 10; i++) {
            if ((menu->flags & 0x20) == 0 &&
                i == (ring_menu_work.sub_menu_a * 5 + ring_menu_work.selected_slot)) {
                continue;
            }
            if (equipped_spell_slots[i] != 0) {
                libdev_get_spell_elem_bonuses(equipped_spell_slots[i], ring_menu_buffer->bonus_stats);
                for (row = 0; row < 8; row++) {
                    ring_menu_buffer->preview_stats[row] += ring_menu_buffer->bonus_stats[row];
                }
            }
        }
        if (player_render_work.equipped_ring_id > 0 && !(menu->flags & 0x20)) {
            libdev_get_ring_elem_bonuses(player_render_work.equipped_ring_id, ring_menu_buffer->bonus_stats);
            for (row = 0; row < 8; row++) {
                ring_menu_buffer->preview_stats[row] += ring_menu_buffer->bonus_stats[row];
            }
        }
        for (i = 0; i < 8; i++) {
            ring_menu_buffer->bonus_stats[i] = 0;
        }
        if (menu->selected > 0) {
            entry_slot = ring_menu_list_entries[menu->selected - 1].slot_id;
            if (menu->flags & 0x20) {
                libdev_get_ring_elem_bonuses((u8)entry_slot, ring_menu_buffer->bonus_stats);
            } else {
                libdev_get_spell_elem_bonuses((u8)entry_slot, ring_menu_buffer->bonus_stats);
            }
        }
        for (row = 0; row < 8; row++) {
            ring_menu_buffer->preview_stats[row] += ring_menu_buffer->bonus_stats[row];
        }
    }

    return (s16)changed;
}

void item_draw_ring_meter_bar(s32 mode, s32 pos_x, s32 pos_y, s32 value) {
    s32 rgba[4];
    s32 coords[2][4];
    f32 tex_uv[4];
    s32 width_scaled;
    f32 u_right;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    u_right = (f32)value * 0.999f * 0.03125f;
    width_scaled = (value * 0xD0) / 32;

    ring_upload_menu_texture(0x26, 0, 0);
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = u_right;
    tex_uv[3] = 0.999f;
    coords[0][0] = (pos_x + 0x6F0) * 16;
    coords[0][1] = (pos_y + 0x795) * 16;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][0] = (pos_x + width_scaled + 0x6F0) * 16;
    coords[1][1] = (pos_y + 0x79B) * 16;
    coords[1][2] = 0;
    coords[1][3] = 0;
    item_gfx_draw_sprite_quad(rgba, coords, 0x4007880521306640ULL, tex_uv, 0x302B4000U, 1);
    item_wait_gif_idle();

    ring_upload_menu_texture(0x25, 0, 0);
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = 0x80;
    if (mode == 0) {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.499f;
    }
    if (mode == 1) {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.501f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
    }
    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[1][0] = (pos_x + 0x7C0) * 16;
    coords[1][1] = (pos_y + 0x7A0) * 16;
    item_gfx_draw_sprite_quad(rgba, coords, 0x40078805A1306640ULL, tex_uv, 0x302B4000U, 1);
    item_wait_gif_idle();
}

void item_draw_ring_detail_panel(s32 ring_id, s32 pos_x, s32 pos_y) {
    s32 rgba[4];
    s32 coords[2][4];
    f32 tex_uv[4];
    char text_buf[0x100];
    char digit_table[16][4];
    s32 cd_entry_id;
    s32 tens;
    s32 ones;
    s32 col_x;
    s32 i;

    memcpy(digit_table, item_catalog_digit_table, sizeof(digit_table));
    item_draw_menu_window(pos_x + 0x10, pos_y + 0x1C, 0x220, 0x8E, 0x80);
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    cd_entry_id = ((ring_id == 0x7F) ? 0 : ring_id) + 0x12C;
    if (item_act_g_poll_cd_read() == cd_entry_id) {
        coords[0][2] = 0;
        coords[0][3] = 0;
        coords[1][2] = 0;
        coords[1][3] = 0;
        for (i = 0; i < 4; i++) {
            ring_upload_256x64_texture(0, item_tex_state->magic_tex_buf + (i * 0x10000));
            rgba[0] = 0x80;
            rgba[1] = 0x80;
            rgba[2] = 0x80;
            rgba[3] = 0x80;
            tex_uv[0] = 0.001f;
            tex_uv[1] = 0.001f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.999f;
            coords[0][0] = (pos_x + 0x6DC) * 16;
            coords[0][1] = (pos_y + 0x7B4 + (i * 0x20)) * 16;
            coords[1][0] = (pos_x + 0x7DC) * 16;
            coords[1][1] = (pos_y + 0x7D4 + (i * 0x20)) * 16;
            item_gfx_draw_sprite_quad(rgba, coords, 0x40078805A0012640ULL, tex_uv, 0x302B4000U, 1);
            item_wait_gif_idle();
        }
    }

    item_act_h_draw_text_fmt_b(pos_x + 0x120, pos_y + 0x28, (s32)(s64)item_detail_label_name, 0);
    item_act_h_draw_text_fmt_a(pos_x + 0x180, pos_y + 0x26, (s32)(s64)spell_entry_table[ring_id].name, 0);
    item_act_h_draw_text_fmt_b(pos_x + 0x120, pos_y + 0x3A, (s32)(s64)item_detail_label_type, 0);
    item_draw_font_text_blend(pos_x + 0x180, pos_y + 0x38,
                 item_ring_ability_labels[item_act_a_get_item_tier(ring_id)]);

    if (spell_entry_table[ring_id].no_mp_cost == 0) {
        item_act_h_draw_text_fmt_b(pos_x + 0x190, pos_y + 0x44, (s32)(s64)"_377(MP used:  )", 0);
        tens = spell_entry_table[ring_id].mp_cost / 10;
        sprintf(text_buf, item_detail_fmt_digit, digit_table[(tens != 0) ? tens : 10]);
        item_act_h_draw_text_fmt_b(pos_x + 0x1D8, pos_y + 0x44, (s32)(s64)text_buf, 0);
        ones = spell_entry_table[ring_id].mp_cost % 10;
        sprintf(text_buf, item_detail_fmt_digit, digit_table[ones]);
        item_act_h_draw_text_fmt_b(pos_x + 0x1E0, pos_y + 0x44, (s32)(s64)text_buf, 0);
    }

    item_act_h_draw_text_fmt_b(pos_x + 0x120, pos_y + 0x54, (s32)(s64)item_detail_label_main, 0);
    item_act_h_draw_text_fmt_b(pos_x + 0x128, pos_y + 0x5C, (s32)(s64)"Attrib.:", 0);
    item_act_a_draw_category_icon(item_get_ring_category(ring_id), pos_x + 0x180, pos_y + 0x55);
    item_act_h_draw_text_fmt_b(pos_x + 0x120, pos_y + 0x6A, (s32)(s64)item_detail_label_attrib, 0);
    item_act_h_draw_text_fmt_b(pos_x + 0x138, pos_y + 0x72, (s32)(s64)item_detail_label_value, 0);

    col_x = pos_x + 0x180;
    for (i = 0; i < 4; i++) {
        item_act_b_draw_element_badge(i, col_x, pos_y + 0x6A);
        sprintf(text_buf, sound_fmt_stat_val, spell_entry_table[ring_id].attrib[i]);
        item_draw_small_font_text(col_x + 0xC, pos_y + 0x69, text_buf, i + 8, 0x100);
        col_x += 0x3A;
    }

    col_x = pos_x + 0x180;
    for (i = 0; i < 3; i++) {
        item_act_b_draw_element_badge(i + 4, col_x, pos_y + 0x74);
        sprintf(text_buf, sound_fmt_stat_val, spell_entry_table[ring_id].attrib[i + 4]);
        item_draw_small_font_text(col_x + 0xC, pos_y + 0x73, text_buf, i + 0xC, 0x100);
        col_x += 0x3A;
    }

    sprintf(text_buf, item_detail_fmt_desc, spell_entry_table[ring_id].desc);
    item_act_h_draw_text_fmt_a(pos_x + 0x70, pos_y + 0xA7, (s32)(s64)text_buf, 0);
    effect_emit_a_draw_element_icon(0, 0x214, 0xB4, 0x80, 0x80);
    item_act_h_draw_text_fmt_b(0x234, 0xB7, (s32)(s64)"_777Back", 0);
}

void item_draw_elem_attrib_panel(s32 pos_x, s32 pos_y, const s16 *attrib) {
    char text_buf[0x80];
    s32 col_x;
    s32 i;

    col_x = pos_x + 0x30;
    for (i = 0; i < 7; i++) {
        item_act_b_draw_element_badge(i, col_x, pos_y + 6);
        sprintf(text_buf, sound_fmt_stat_val, attrib[i]);
        item_draw_small_font_text(col_x - 0x1C, pos_y + 0x10, text_buf,
                                  item_act_b_get_stat_color(attrib[i]), 0xF0);
        col_x += 0x38;
    }
}
