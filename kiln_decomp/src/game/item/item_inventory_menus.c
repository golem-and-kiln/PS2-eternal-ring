/* Weapon equip, status detail, item, ring, and magic gem inventory menu handlers. */
#include "common.h"
#include "item/item_inventory_menus.h"
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <string.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static void item_populate_inventory_list(u32 flags, s16 icon_id, const u8 *entry_table, s32 entry_stride,
                                         s32 name_offset) {
    s32 i;

    ring_menu_buffer->list_menu.flags = flags;
    ring_menu_buffer->list_menu.icon_id = icon_id;
    ring_menu_buffer->list_menu.item_count = (s16)ring_menu_entry_count;
    ring_menu_buffer->list_menu.prev_selected = 0x3E7;
    ring_menu_buffer->list_menu.pos_x = 0x10;
    ring_menu_buffer->list_menu.pos_y = 0x1C;
    ring_menu_buffer->list_menu.width = 0x120;
    ring_menu_buffer->list_menu.height = 0x88;
    ring_menu_buffer->list_menu.page_rows = 0xB;
    ring_menu_buffer->list_menu.selected = 0;

    for (i = 0; i < ring_menu_entry_count; i++) {
        strcpy(ring_menu_buffer->names[i],
               (const char *)&entry_table[ring_menu_list_entries[i].slot_id * entry_stride + name_offset]);
    }
    for (i = 0; i < ring_menu_entry_count; i++) {
        ring_menu_buffer->icon_ids[i] = ring_menu_list_entries[i].quantity;
    }
    for (i = 0; i < ring_menu_entry_count; i++) {
        ring_menu_buffer->magic_ids[i] = ring_menu_list_entries[i].category;
    }

    item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
}

void item_step_weapon_equip_menu(void) {
    s32 i;
    s32 discovered_count;
    s16 initial_selected;
    s32 menu_result;
    s8 slot_id;

    item_draw_menu_screen_frame();
    if (ring_menu_work.weapon_choice_open == 0) {
        effect_open_config_menu(0xA, 0);
        ring_menu_work.weapon_choice_open = 1;
    }

    if (ring_menu_work.sub_state == 0) {
        ring_menu_work.preview_item_id = 0;
        ring_menu_work.sub_state = 1;
        item_act_a_set_cursor_target(0x10, 0x68, 0xC);
        for (i = 0; i < 8; i++) {
            ring_menu_buffer->preview_stats[i] = game_work_state.elem_stats[i];
        }
        sound_w49_a_build_ring_list(1);

        discovered_count = 0;
        for (i = 0; i < 0x10; i++) {
            if (ring_icon_flags[i] != 0) {
                discovered_count += 1;
            }
        }

        ring_menu_buffer->list_menu.item_count = (s16)(ring_menu_entry_count + 1);
        initial_selected = 0;
        if (player_render_work.equipped_weapon_id == 0) {
            initial_selected = (s16)(discovered_count != 0);
        }

        ring_menu_buffer->list_menu.flags = 0x2B;
        ring_menu_buffer->list_menu.selected = initial_selected;
        ring_menu_buffer->list_menu.prev_selected = 0x3E7;
        ring_menu_buffer->list_menu.pos_x = 0x18;
        ring_menu_buffer->list_menu.pos_y = 0x60;
        ring_menu_buffer->list_menu.width = 0xF8;
        ring_menu_buffer->list_menu.height = 0x46;
        ring_menu_buffer->list_menu.page_rows = 6;

        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->names[i + 1],
                   (const char *)&ring_info_table[(ring_menu_list_entries[i].slot_id << 8) + 0x3C]);
        }
        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->icon_ids[i + 1] = ring_menu_list_entries[i].quantity;
        }
        item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
    }

    ring_menu_work.step += 1;
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0xE0, 0xA, "Weapons equipped");
    sound_draw_element_stats(0x168, 0x1A, 0xC0, ring_menu_work.sub_state);

    if (ring_menu_work.sub_state == 1) {
        effect_update_config_menu(0xA, -1);
        item_w28_i_draw_item_preview(3, ring_menu_work.preview_item_id, 0x18, 0x38);
        menu_result = item_step_list_menu(&ring_menu_buffer->list_menu);
        if (menu_result == 1) {
            slot_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected - 1].slot_id;
            ring_menu_work.preview_item_id = slot_id;
            ring_load_category_desc(3, slot_id);
        }
        if (menu_result == 9) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 0x10 + 0x70, 8);
            return;
        }
        if (menu_result == 4) {
            slot_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected - 1].slot_id;
            player_equipped_weapon_id = (u8)slot_id;
            if (slot_id == 0) {
                ring_format_accessory_name();
                libdev_recalc_player_elem_stats();
                ring_menu_work.step = 0;
                ring_menu_work.sub_state = 0;
            } else {
                ring_menu_work.sub_state = 2;
                ring_menu_work.pending_cd_idx = (s16)(slot_id + 0x320);
            }
            return;
        }
    } else if (ring_menu_work.sub_state == 2) {
        effect_draw_menu_cursor(0x230, 0xB2, 0);
        item_w28_i_draw_item_preview(3, ring_menu_work.preview_item_id, 0x18, 0x38);
        if (cd_archive_state.active_entry == 0) {
            save_cd_read_entry(ring_menu_work.pending_cd_idx, memory_stage_pool_base, 1, 0);
            ring_menu_work.sub_state = 3;
        }
    } else if (ring_menu_work.sub_state == 3) {
        effect_update_config_menu(0xA, -1);
        item_w28_i_draw_item_preview(3, ring_menu_work.preview_item_id, 0x18, 0x38);
        effect_draw_menu_cursor(0x230, 0xB2, 0);
        if (cd_archive_state.last_completed == ring_menu_work.pending_cd_idx + 1) {
            item_w29_c_init_stage_model(&stage_model_work, memory_stage_pool_base, player_equipped_weapon_id);
            ring_format_accessory_name();
            libdev_recalc_player_elem_stats();
            ring_menu_work.step = 0;
            ring_menu_work.sub_state = 0;
        }
    }
}

void item_step_status_detail_menu(void) {
    s32 slide;
    s32 anim_step;

    ring_menu_work.step += ring_menu_work.sub_state;
    if (ring_menu_work.step < 9) {
        if (ring_menu_work.step == 1) {
            item_act_a_set_cursor_target(-0x40, 0x70, 0xC);
        }
        if (ring_menu_work.sub_state == -1) {
            item_draw_menu_screen_frame();
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.page_index = 2;
        } else {
            item_draw_menu_screen_frame();
            slide = (8 - ring_menu_work.step) * 2;
            item_draw_status_summary_panel(0x1C, slide * 0xC - 0xB0);
            sound_draw_clock_header(0x288 - (slide * 0xF8) / 16, 0x14);
            sound_draw_element_stats(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        }
    } else if (ring_menu_work.step < 0x19) {
        item_draw_menu_screen_frame();
        anim_step = ring_menu_work.step - 8;
        item_draw_menu_bar(0x98, anim_step * 4 - 0x38, 0x80, 0xE8, 1);
        item_draw_font_text_blend(0xF2, anim_step * 4 - 0x36, "Status Detail");
        effect_update_config_menu(8, -1);
        item_draw_status_detail_panel(0x280 - anim_step * 0x28, 0);
    } else {
        item_draw_menu_screen_frame();
        item_draw_menu_bar(0x98, 8, 0x80, 0xE8, 1);
        item_draw_font_text_blend(0xF2, 0xA, "Status Detail");
        item_draw_status_detail_panel(0, 0);
        if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
            item_act_g_play_cancel_sfx(2);
            ring_menu_work.step = 0x18;
            ring_menu_work.sub_state = -1;
        }
    }
}

void item_step_item_inventory_menu(void) {
    s32 menu_result;
    s32 choice;
    s8 slot_id;

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0x122, 0xA, item_menu_label_items);

    if (ring_menu_work.step == 0) {
        sound_w47_e_build_item_list();
        item_populate_inventory_list(0x8C, 0, item_info_table, 0x80, 4);
    }

    item_draw_menu_window(0x170, 0x6C, 0xC0, 0, 0x60);
    item_act_a_draw_item_icon(7, 6, 0x180, 0x70);
    if (game_work_state.quick_item_id != 0) {
        item_act_h_draw_text_fmt_a(0x188, 0x7C,
                                   (s32)(s64)&item_info_table[(game_work_state.quick_item_id << 7) + 4], 0);
    }

    item_draw_catalog_entry_summary(0, ring_menu_work.preview_item_id, 0x170, 0x1C, 1);
    menu_result = item_step_list_menu(&ring_menu_buffer->list_menu);

    if (menu_result == 1) {
        slot_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
        ring_menu_work.preview_item_id = slot_id;
        ring_load_category_desc(0, slot_id);
    }
    if (menu_result == 4) {
        ring_menu_buffer->list_menu.flags |= 0x10U;
        ring_menu_work.preview_item_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
        effect_open_config_menu(9, 0);
        item_use_prompt_mode = 2;
        ring_menu_work.sub_state = 1;
    }
    if (menu_result == 6) {
        item_act_g_play_cancel_sfx(1);
        if (game_work_state.quick_item_id == ring_menu_work.preview_item_id) {
            game_work_state.quick_item_id = 0;
        } else {
            game_work_state.quick_item_id = (s16)(u16)ring_menu_work.preview_item_id;
        }
    }
    if (menu_result == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
        return;
    }

    if (ring_menu_work.sub_state == 1) {
        choice = effect_update_config_menu(9, 0);
        if (choice == 0) {
            ring_menu_work.sub_state = 0;
            ring_menu_buffer->list_menu.flags &= ~0x10U;
        } else if (choice == 8) {
            ring_menu_buffer->list_menu.prev_selected = 0x3E7;
        } else if ((choice & 0x100) != 0) {
            if ((choice & 0xFF) == 0) {
                menu_state_work_buf.item_action = ring_menu_work.sub_state;
                menu_state_work_buf.item_id = (u16)ring_menu_work.preview_item_id;
                ring_menu_work.result = -1;
                return;
            }
            item_use_choice_action = ring_menu_work.sub_state;
        }
    }

    ring_menu_work.step += 1;
}

void item_step_ring_inventory_menu(void) {
    s32 menu_result;
    s32 row_offset;
    s32 panel_y;
    s8 slot_id;

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0x122, 0xA, item_menu_label_rings);

    if (ring_menu_work.step == 0) {
        ring_build_owned_list();
        item_populate_inventory_list(0x4C, 1, (const u8 *)spell_entry_table, 0x100, 0x40);
    }

    item_draw_catalog_entry_summary(1, ring_menu_work.preview_item_id, 0x170, 0x1C, 1);
    menu_result = item_step_list_menu(&ring_menu_buffer->list_menu);
    ring_menu_work.step += 1;

    if (ring_menu_work.sub_state == 0) {
        if (menu_result == 1) {
            slot_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
            ring_menu_work.preview_item_id = slot_id;
            ring_load_category_desc(1, slot_id);
        }
        if (menu_result == 9) {
            ring_menu_work.selected_slot = 0;
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
        }
        if (menu_result == 5) {
            item_act_g_play_cancel_sfx(1);
            ring_menu_work.selected_slot = (s16)(ring_menu_work.selected_slot == 0);
        }
    }

    if (ring_menu_work.selected_slot == 1) {
        row_offset = (ring_menu_buffer->list_menu.selected - ring_menu_buffer->list_menu.scroll) * 0xE;
        panel_y = row_offset + 0x30;
        if (panel_y >= 0xAA) {
            panel_y = row_offset + 4;
        }
        ring_draw_shaded_quad(0x40, panel_y, 0x1A0, 0x20, 0xC0);
        item_draw_menu_window(0x40, panel_y, 0x160, 0, 0x90);
        item_draw_elem_attrib_panel(0x40, panel_y, spell_entry_table[ring_menu_work.preview_item_id].attrib);
    }
}

void item_step_mag_gem_inventory_menu(void) {
    s32 menu_result;
    s8 slot_id;

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0x110, 0xA, "Mag Gems");

    if (ring_menu_work.step == 0) {
        ring_build_magic_list();
        item_populate_inventory_list(0xC, 2, magic_info_table, 0x80, 4);
    }

    item_draw_catalog_entry_summary(2, ring_menu_work.preview_item_id, 0x170, 0x1C, 1);
    menu_result = item_step_list_menu(&ring_menu_buffer->list_menu);

    if (menu_result == 1) {
        slot_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
        ring_menu_work.preview_item_id = slot_id;
        ring_load_category_desc(2, slot_id);
    }
    if (menu_result == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
        return;
    }

    ring_menu_work.step += 1;
}
