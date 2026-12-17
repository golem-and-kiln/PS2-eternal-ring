/* Ring catalog encyclopedia grid, pause/equip root menu, hand select, and slot equip UI. */
#include "common.h"
#include "item/item_ring_equip_menu.h"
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

static s32 item_draw_catalog_ring_cell(s32 ring_id, s32 pos_x, s32 pos_y, s32 prev_icon) {
    s32 word_idx = ring_id >> 5;
    s32 bit_idx = ring_id & 0x1F;
    s32 icon_id = (((s32)ring_owned_bitmask[word_idx] >> bit_idx) & 1) ? ring_id : 0x74;
    s32 shade = 0x40;

    if (icon_id != 0x74) {
        shade = (((s32)item_ring_owned_mask[word_idx] >> bit_idx) & 1) ? 0x80 : 0x30;
    }

    effect_w28_e_draw_item_icon(icon_id, pos_x, pos_y, shade, 0x80, prev_icon != icon_id);
    return icon_id;
}

static s16 item_catalog_slot_to_ring_id(u16 slot) {
    if (slot < 0x11U) {
        return (s16)(slot + 1);
    }
    if ((u32)(slot - 0x11U) < 0x11U) {
        return (s16)(slot + 0x2C);
    }
    if ((u32)(slot - 0x22U) < 0x11U) {
        return (s16)(slot + 7);
    }
    if ((u32)(slot - 0x33U) < 0x11U) {
        return (s16)(slot - 0x1E);
    }
    if ((u32)(slot - 0x44U) < 9U) {
        return (s16)(slot + 0xD);
    }
    if ((u32)(slot - 0x55U) < 9U) {
        return (s16)(slot + 6);
    }
    if ((u32)(slot - 0x66U) < 3U) {
        return (s16)(slot - 0x54);
    }
    if ((u32)(slot - 0x69U) < 3U) {
        return (s16)(slot - 0x1B);
    }
    if ((u32)(slot - 0x6CU) < 3U) {
        return (s16)(slot - 0x32);
    }
    if ((u32)(slot - 0x6FU) < 3U) {
        return (s16)(slot - 0x49);
    }
    if ((s16)slot == 0x72) {
        return 0x5A;
    }
    if ((s16)slot == 0x73) {
        return 0x64;
    }
    return -1;
}

static void item_refresh_mag_ring_equip_state(void) {
    s32 i;

    game_work_state.equipped_mag_count = 0;
    for (i = 0; i < 5; i++) {
        if (game_work_state.equipped_rings[i] != 0) {
            game_work_state.equipped_mag_count += 1;
        }
    }

    for (i = 0; i < 5; i++) {
        if (game_work_state.equipped_rings[i] != 0) {
            game_work_state.active_mag_slot = (u8)i;
            break;
        }
    }

    ring_update_equipped_names();
    libdev_recalc_player_elem_stats();
}

void item_step_ring_catalog_menu(void) {
    char text_buf[0x40];
    s32 pulse_mod;
    s32 cursor_alpha;
    s32 prev_icon;
    s32 row;
    s32 col;
    s32 bg_icon;
    s32 ring_id;
    s32 dpad_dir;
    s16 prev_slot;
    s16 next_slot;
    s16 cursor_slot;
    s16 selected_ring_id;

    item_draw_menu_bar(0xC8, 0xA, 0x80, effect_config_menus[0x14].width, 0);
    item_draw_font_text_blend(0xE4, 0xC, effect_config_menus[0x14].labels[2]);

    switch (item_tex_state->detail_state) {
    case 1:
        item_draw_ring_detail_panel(item_tex_state->detail_ring_id, 0, 0);
        if (cd_archive_state.active_entry == 0) {
            ring_load_ring_desc(item_tex_state->detail_ring_id, item_tex_state->magic_tex_buf);
            item_tex_state->detail_state += 1;
        }
        return;

    case 2:
        item_draw_ring_detail_panel(item_tex_state->detail_ring_id, 0, 0);
        if ((pad_buttons_held.raw & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
            item_act_g_play_cancel_sfx(2);
            item_tex_state->input_cooldown = 5;
            item_tex_state->detail_state = 0;
            item_tex_state->detail_ring_id = 0;
            item_tex_state->desc_loaded = 0;
        }
        return;

    default:
        break;
    }

    if (item_tex_state->input_cooldown > 0) {
        item_tex_state->input_cooldown -= 1;
    } else {
        item_tex_state->input_cooldown = 0;
    }

    pulse_mod = item_tex_state->frame_count % 0x40;
    if (pulse_mod < 0x20) {
        cursor_alpha = pulse_mod;
    } else {
        cursor_alpha = 0x40 - pulse_mod;
    }
    cursor_alpha = cursor_alpha * 2 + 0x40;

    item_act_a_draw_all_category_icons(0xC, 0x1F);
    item_draw_menu_window(0xC, 0x98, 0x19C, 0x1E, 0x60);
    item_draw_menu_window(0x1F0, 0x98, 0x40, 0x1E, 0x60);

    prev_icon = 0x3E7;
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 0x11; col++) {
            bg_icon = row + 0x6E;
            if (col >= 9 && row > 3) {
                bg_icon = 0x75;
            }
            effect_w28_e_draw_item_icon(bg_icon, col * 0x20 + 0x50, row * 0x10 + 0x1C, 0x80, 0x70,
                                        prev_icon != bg_icon);
            prev_icon = bg_icon;
        }
    }

    for (col = 0; col < 0x11; col++) {
        if (col < 0xC) {
            bg_icon = col / 3;
        } else if (col == 0xC) {
            bg_icon = 4;
        } else if (col == 0xD) {
            bg_icon = 5;
        } else {
            bg_icon = 7;
        }
        effect_w28_e_draw_item_icon(bg_icon + 0x6E, col * 0x20 + 0x50, 0x80, 0x80, 0x70, prev_icon != bg_icon);
        prev_icon = bg_icon;
    }

    for (row = 0; row < 6; row++) {
        for (col = 0; col < 0x11; col++) {
            if (row >= 4) {
                if (col >= 9) {
                    continue;
                }
                ring_id = row * 0xA + col + 0x29;
            } else if (row == 1) {
                ring_id = col + 0x3D;
            } else if (row == 3) {
                ring_id = col + 0x15;
            } else {
                ring_id = row * 0x14 + col + 1;
            }
            prev_icon = item_draw_catalog_ring_cell(ring_id, col * 0x20 + 0x50, row * 0x10 + 0x1C, prev_icon);
        }
    }

    for (col = 0; col < 0xE; col++) {
        if (col <= 2) {
            ring_id = col + 0x12;
        } else if (col <= 5) {
            ring_id = col + 0x4B;
        } else if (col <= 8) {
            ring_id = col + 0x34;
        } else if (col <= 0xB) {
            ring_id = col + 0x1D;
        } else if (col == 0xC) {
            ring_id = 0x5A;
        } else {
            ring_id = 0x64;
        }
        prev_icon = item_draw_catalog_ring_cell(ring_id, col * 0x20 + 0x50, 0x80, prev_icon);
    }

    dpad_dir = item_poll_menu_repeat_input(3);
    switch (dpad_dir) {
    case 0x80:
        item_act_g_play_cancel_sfx(4);
        item_tex_state->input_cooldown = 2;
        next_slot = item_tex_state->cursor_slot - 1;
        if (next_slot < 0) {
            item_tex_state->cursor_slot = 0;
        } else {
            item_tex_state->cursor_slot = next_slot;
            item_tex_state->desc_loaded = 0;
        }
        break;

    case 0x20:
        item_act_g_play_cancel_sfx(4);
        item_tex_state->input_cooldown = 2;
        next_slot = item_tex_state->cursor_slot + 1;
        if (next_slot >= 0x77) {
            item_tex_state->cursor_slot = 0x76;
        } else {
            item_tex_state->cursor_slot = next_slot;
            item_tex_state->desc_loaded = 0;
        }
        break;

    case 0x10:
        item_act_g_play_cancel_sfx(4);
        prev_slot = item_tex_state->cursor_slot;
        item_tex_state->input_cooldown = 2;
        next_slot = prev_slot - 0x11;
        if (next_slot < 0) {
            item_tex_state->cursor_slot = prev_slot;
        } else {
            item_tex_state->cursor_slot = next_slot;
            item_tex_state->desc_loaded = 0;
        }
        break;

    case 0x40:
        item_act_g_play_cancel_sfx(4);
        prev_slot = item_tex_state->cursor_slot;
        item_tex_state->input_cooldown = 2;
        next_slot = prev_slot + 0x11;
        if (next_slot >= 0x77) {
            item_tex_state->cursor_slot = prev_slot;
        } else {
            item_tex_state->cursor_slot = next_slot;
            item_tex_state->desc_loaded = 0;
        }
        break;

    default:
        break;
    }

    if (item_tex_state->desc_loaded == 0) {
        selected_ring_id = item_catalog_slot_to_ring_id((u16)item_tex_state->cursor_slot);
        item_tex_state->selected_ring_id = selected_ring_id;
        if (selected_ring_id != -1) {
            if (!(((s32)game_work_state.ring_discovered_mask[selected_ring_id >> 5] >> (selected_ring_id & 0x1F)) &
                  1)) {
                item_tex_state->selected_ring_id = 0;
            }
            if (item_tex_state->selected_ring_id != 0) {
                ring_load_category_desc(1, item_tex_state->selected_ring_id);
            }
        }
        item_tex_state->desc_loaded = 1;
    }

    cursor_slot = item_tex_state->cursor_slot;
    if (cursor_slot < 0x66) {
        effect_w28_e_draw_item_icon(0x76, (cursor_slot % 0x11) * 0x20 + 0x50, (cursor_slot / 0x11) * 0x10 + 0x1C, 0x80,
                                    cursor_alpha, 2);
    } else {
        effect_w28_e_draw_item_icon(0x76, (cursor_slot % 0x11) * 0x20 + 0x50, 0x80, 0x80, cursor_alpha, 2);
    }

    selected_ring_id = item_tex_state->selected_ring_id;
    if (selected_ring_id > 0) {
        item_draw_catalog_entry_summary(1, selected_ring_id, 0x20, 0x96, 0xFF);
        selected_ring_id = item_tex_state->selected_ring_id;
        if (((s32)item_ring_owned_mask[selected_ring_id >> 5] >> (selected_ring_id & 0x1F)) & 1) {
            item_act_h_draw_text_fmt_b(0x140, 0xA6, "_777QTY Owned:");
            sprintf(text_buf, "_777%2d", ring_owned_counts[item_tex_state->selected_ring_id]);
            item_act_h_draw_text_fmt_b(0x1A0, 0xA6, text_buf);
            item_act_h_draw_text_fmt_b(0x140, 0xB0, "_777MP used  :");
            if (spell_entry_table[item_tex_state->selected_ring_id].no_mp_cost != 0) {
                sprintf(text_buf, "_777--");
            } else {
                sprintf(text_buf, "_777%2d", spell_entry_table[item_tex_state->selected_ring_id].mp_cost);
            }
            item_act_h_draw_text_fmt_b(0x1A0, 0xB0, text_buf);
        } else {
            item_act_h_draw_text_fmt_b(0x140, 0xA6, "_333QTY Owned:");
            sprintf(text_buf, "_333%2d", ring_owned_counts[item_tex_state->selected_ring_id]);
            item_act_h_draw_text_fmt_b(0x1A0, 0xA6, text_buf);
        }
    }

    effect_emit_a_draw_element_icon(1, 0x1F8, 0xA8, 0x80, 0x80);
    effect_emit_a_draw_element_icon(0, 0x1F8, 0xBA, 0x80, 0x80);
    item_act_h_draw_text_fmt_b(0x218, 0xAB, "_777See Detail");
    item_act_h_draw_text_fmt_b(0x218, 0xBD, "_777Back");

    if ((pad_buttons_held.raw & 0x4000) != 0 && (pad_buttons_pressed & 0x4000) != 0 &&
        item_tex_state->input_cooldown == 0) {
        if (item_tex_state->selected_ring_id > 0) {
            item_act_g_play_cancel_sfx(1);
            item_tex_state->detail_state = 1;
            item_tex_state->detail_ring_id = item_tex_state->selected_ring_id;
        }
        return;
    }

    if ((pad_buttons_held.raw & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
        item_tex_state->state = 0;
        item_act_c_clear_ring_slots();
        item_act_g_play_cancel_sfx(2);
    }
}

void item_step_equip_root_menu(void) {
    s32 step;
    s32 choice;

    if (ring_menu_work.step == 0) {
        effect_open_config_menu(0, ring_menu_work.page_index);
    }

    item_draw_menu_screen_frame();
    step = ring_menu_work.step;
    if (step >= 0x11) {
        step = 0x10;
    }

    item_draw_status_summary_panel(0x1C, step * 0xC - 0xB0);
    sound_draw_clock_header(0x288 - (step * 0xF8) / 16, 0x14);
    sound_draw_element_stats(0x1A0, 0xE0 - (step * 0x74) / 16, 0x90, 0);

    choice = effect_update_config_menu(0, (step != 0x10) ? -1 : 0);
    if (choice == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 2;
        item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 0x10 + 0x70, 8);
        return;
    }

    if ((choice & 0x100) != 0 && (u32)(choice & 0xFF) < 5U) {
        switch (choice & 0xFF) {
        case 0:
            ring_clear_menu_selection();
            ring_menu_work.state = 7;
            ring_menu_work.page_index = 0;
            effect_open_config_menu(5, ring_menu_work.sub_menu_b);
            break;

        case 1:
            ring_clear_menu_selection();
            ring_menu_work.state = 3;
            ring_menu_work.page_index = 1;
            effect_open_config_menu(1, ring_menu_work.sub_menu_a);
            break;

        case 2:
            ring_clear_menu_selection();
            ring_menu_work.state = 5;
            ring_menu_work.sub_state = 1;
            break;

        case 3:
            ring_clear_menu_selection();
            ring_menu_work.state = 6;
            ring_menu_work.page_index = 3;
            effect_open_config_menu(4, ring_menu_work.sub_menu_c);
            break;

        case 4:
            ring_clear_menu_selection();
            ring_menu_work.state = 0x14;
            ring_menu_work.page_index = 4;
            break;

        default:
            break;
        }
        return;
    }

    ring_menu_work.step += 1;
}

void item_step_ring_hand_menu(void) {
    s32 step;
    s32 choice;
    s32 slide;
    s32 elem_x;
    s32 elem_w;

    step = ring_menu_work.step;
    if (ring_menu_work.sub_state == 0) {
        item_draw_menu_screen_frame();
        item_draw_status_summary_panel(0x1C, 0x10);
        sound_draw_clock_header(0x190, 0x14);
        sound_draw_element_stats(0x1A0, 0x6C, 0x90, 0);
        effect_update_config_menu(0, -1);
        choice = effect_update_config_menu(1, 0);
        if (choice == 0) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.step = 0x10;
        } else if (choice == 8) {
            item_act_a_set_cursor_target(0x2C, ring_menu_work.page_index * 0x10 + 0x70, 0xC);
        } else if ((choice & 0x100) != 0) {
            ring_menu_work.sub_state = 1;
            ring_menu_work.sub_menu_a = (s16)(choice & 0xFF);
            effect_emit_a_close_menu(0);
            effect_emit_a_close_menu(1);
        }
        return;
    }

    item_draw_menu_screen_frame();
    slide = 0x10 - step;
    item_draw_status_summary_panel(0x1C, slide * 0xC - 0xB0);
    sound_draw_clock_header(0x288 - (slide * 0xF8) / 16, 0x14);

    elem_x = 0x1A0;
    elem_w = 0x90;
    if (ring_menu_work.sub_menu_a == 0 || ring_menu_work.sub_menu_a == 2) {
        elem_w = step * 3 + 0x90;
        elem_x = 0x1A0 - (step * 0x38) / 16;
    } else if (ring_menu_work.sub_menu_a == 1) {
        elem_w = step * 3 + 0x90;
        elem_x = 0x1A0 - (step * 0x178) / 16;
    }

    sound_draw_element_stats(elem_x, 0x6C - (step * 0x52) / 16, elem_w, 0);
    ring_menu_work.step += 1;
    if (ring_menu_work.step >= 0x11) {
        ring_clear_menu_selection();
        if (ring_menu_work.sub_menu_a < 2) {
            ring_menu_work.state = 4;
            ring_update_equipped_names();
        } else {
            ring_menu_work.state = 0xF;
            ring_format_accessory_name();
        }
    }
}

void item_step_ring_slot_menu(void) {
    s16 hand;
    s32 choice;
    s16 list_choice;
    s32 i;
    s32 equip_idx;
    s8 ring_id;
    s32 preview_x;
    s32 cd_entry;

    item_draw_menu_screen_frame();
    hand = ring_menu_work.sub_menu_a;
    if (ring_menu_work.step == 0) {
        effect_open_config_menu(hand + 2, 0);
    }
    ring_menu_work.step += 1;

    item_draw_menu_bar(0x90, 8, 0x80, 0x100, 1);
    if (hand == 0) {
        sound_draw_element_stats(0x168, 0x1A, 0xC0, ring_menu_work.sub_state);
        item_draw_font_text_blend(0xC2, 0xA, "(L) Mag Ring equipped");
        effect_emit_a_noop();
    } else if (hand == 1) {
        sound_draw_element_stats(0x28, 0x1A, 0xC0, ring_menu_work.sub_state);
        item_draw_font_text_blend(0xBC, 0xA, "(R) Attr Ring equipped");
        effect_emit_a_noop();
    }

    if (ring_menu_work.sub_state == 0) {
        choice = effect_update_config_menu(hand + 2, 0);
        if (choice == 0) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 0x10 + 0x70, 8);
        } else if ((choice & 0x100) != 0) {
            s16 slot_idx = (s16)(choice & 0xFF);

            ring_menu_work.sub_state = 1;
            ring_menu_work.preview_ring_id = 0;
            ring_menu_work.selected_slot = slot_idx;
            item_act_a_set_cursor_target((hand != 0) ? 0x120 : 0x10, 0x68, 0xC);

            for (i = 0; i < 8; i++) {
                ring_menu_buffer->preview_stats[i] = game_work_state.elem_stats[i];
            }

            ring_build_filtered_list(ring_menu_work.sub_menu_a, 1);
            ring_menu_buffer->list_menu.item_count = (s16)(ring_menu_entry_count + 1);
            ring_menu_buffer->list_menu.selected = 0;
            if (game_work_state.equipped_rings[slot_idx + hand * 5] == 0) {
                ring_menu_buffer->list_menu.selected = (ring_menu_entry_count != 0) ? 1 : 0;
            }
            ring_menu_buffer->list_menu.prev_selected = 0x3E7;
            ring_menu_buffer->list_menu.pos_x = (hand == 0) ? 0x18 : 0x138;
            ring_menu_buffer->list_menu.flags = 3;
            ring_menu_buffer->list_menu.pos_y = 0x60;
            ring_menu_buffer->list_menu.width = 0xF8;
            ring_menu_buffer->list_menu.height = 0x46;
            ring_menu_buffer->list_menu.page_rows = 6;

            for (i = 0; i < ring_menu_entry_count; i++) {
                strcpy(ring_menu_buffer->names[i + 1], spell_entry_table[ring_menu_list_entries[i].slot_id].name);
            }
            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->icon_ids[i + 1] = ring_menu_list_entries[i].quantity;
            }
            item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
        }
    }

    preview_x = (hand != 0) ? 0x130 : 0x18;
    if (ring_menu_work.sub_state == 1) {
        effect_update_config_menu(hand + 2, -1);
        item_w28_i_draw_item_preview(1, ring_menu_work.preview_ring_id, preview_x, 0x38);
        list_choice = item_step_list_menu(&ring_menu_buffer->list_menu);
        if (list_choice == 1) {
            ring_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected - 1].slot_id;
            ring_menu_work.preview_ring_id = ring_id;
            ring_load_category_desc(1, ring_id);
        }
        if (list_choice == 9) {
            item_act_a_move_cursor_to_slot(hand + 2, ring_menu_work.selected_slot, 0xC);
            ring_menu_work.sub_state = 0;
        }
        if (list_choice == 2) {
            game_work_state.charge_gauge = 0;
            equip_idx = ring_menu_work.selected_slot + hand * 5;
            ring_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected - 1].slot_id;
            game_work_state.equipped_rings[equip_idx] = (u8)ring_id;
            if (equip_idx < 5 && spell_entry_table[ring_id].has_magic_tex > 0) {
                ring_menu_work.sub_state = 2;
                ring_menu_work.pending_cd_idx = (s16)(spell_entry_table[ring_id].magic_id + 0x5DC);
                return;
            }
            item_refresh_mag_ring_equip_state();
            ring_menu_work.sub_state = 0;
            item_act_a_move_cursor_to_slot(hand + 2, ring_menu_work.selected_slot, 0xC);
        }
    } else if (ring_menu_work.sub_state == 2) {
        effect_update_config_menu(hand + 2, -1);
        effect_draw_menu_cursor(0x18, 0xB8, 0);
        if (cd_archive_state.active_entry == 0) {
            save_cd_read_entry(ring_menu_work.pending_cd_idx, stage_asset_buf_a, 1, 0);
            ring_menu_work.sub_state = 3;
        }
    } else if (ring_menu_work.sub_state == 3) {
        effect_update_config_menu(hand + 2, -1);
        item_w28_i_draw_item_preview(1, ring_menu_work.preview_ring_id, preview_x, 0x38);
        effect_draw_menu_cursor(0x18, 0xB8, 0);
        cd_entry = ring_menu_work.pending_cd_idx + 1;
        if (cd_archive_state.last_completed == cd_entry) {
            gfx_cache_texture_table_slot(stage_asset_buf_a, ring_menu_work.selected_slot + hand * 5);
            item_refresh_mag_ring_equip_state();
            ring_menu_work.sub_state = 0;
            item_act_a_move_cursor_to_slot(hand + 2, ring_menu_work.selected_slot, 0xC);
        }
    }
}
