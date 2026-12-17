/* Memory card save/load slot and execution menus, plus gem shop menu initialization. */
#include "common.h"
#include "item/item_save_load_and_shop_init.h"

static void item_poll_mc_slot_selection(void) {
    s32 choice = effect_update_config_menu(6, 0);
    s32 port;

    if (choice == 0) {
        ring_clear_menu_selection();
        if (ring_menu_open_mode == 0) {
            ring_menu_work.state = 1;
        } else {
            ring_menu_work.result = -1;
        }
        return;
    }

    port = choice & 0xFF;
    if ((choice & 0x100) != 0) {
        ring_menu_work.sub_state = 1;
        item_mc_selected_port = port;
        ring_menu_work.mc_slot_choice = (s16)port;
        item_act_a_set_cursor_target(0x294, 0x70, 0xC);
    }
}

static void item_draw_mc_slot_header(const char *prefix) {
    item_draw_font_text_blend(0x8C, 0xA, prefix);
    if (item_mc_selected_port == 0) {
        item_draw_font_text_blend(0x11C, 0xA, "MEMORY CARD Slot 1");
    }
    if (item_mc_selected_port == 1) {
        item_draw_font_text_blend(0x11C, 0xA, "MEMORY CARD Slot 2");
    }
}

void item_step_load_data_menu(void) {
    s32 slide;

    ring_menu_work.step += 1;
    if (ring_menu_work.step < 9) {
        item_draw_menu_screen_frame();
        if (ring_menu_open_mode != 2) {
            slide = (8 - ring_menu_work.step) * 2;
            item_draw_status_summary_panel(0x1C, slide * 0xC - 0xB0);
            sound_draw_clock_header(0x288 - ((slide * 0xF8) >> 4), 0x14);
            sound_draw_element_stats(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
            return;
        }
        ring_menu_work.step = 8;
        return;
    }

    if (ring_menu_work.step == 9) {
        effect_open_config_menu(6, ring_menu_work.mc_slot_choice);
    }

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0x10A, 0xA, "Load Data");
    if (ring_menu_work.sub_state == 0) {
        item_poll_mc_slot_selection();
    } else {
        ring_clear_menu_selection();
        ring_menu_work.state = 0x15;
        item_w44_h_clear_icon_flag();
    }
}

void item_step_load_card_exec(void) {
    s32 mc_status;

    if (ring_menu_work.sub_state > 0) {
        ring_menu_work.sub_state += 1;
        if (ring_menu_work.sub_state >= 9) {
            ring_clear_menu_selection();
            ring_menu_work.result = -2;
        }
        return;
    }

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0x24, 8, 0x80, 0x1D8, 1);
    item_draw_mc_slot_header("Load Data - ");

    if (ring_menu_work.step == 0) {
        McSave_InitWork(item_mc_selected_port, 1);
        effect_open_config_menu(0x11, 0);
    }
    ring_menu_work.step += 1;

    mc_status = ui_mc_save_step_dispatch();
    switch (mc_status) {
    case 1:
        ring_menu_work.sub_state = 1;
        break;
    case 0:
        break;
    case -1:
        ring_clear_menu_selection();
        ring_menu_work.state = 0x14;
        item_w44_h_set_icon_flag();
        break;
    }
}

void item_step_save_data_menu(void) {
    if (ring_menu_work.step == 0) {
        effect_open_config_menu(6, ring_menu_work.mc_slot_choice);
        save_cd_read_entry(item_save_icon_cd_offset + 0x4B0, stage_asset_buf_c, 1, 0);
    }
    ring_menu_work.step += 1;

    item_draw_menu_screen_frame();
    item_draw_gem_slot_bar(0xB0, 8, 0x80, 0xC0, 2);
    item_draw_font_text_blend(0x10A, 0xA, "Save Data");
    if (ring_menu_work.sub_state == 0) {
        item_poll_mc_slot_selection();
    } else {
        effect_draw_menu_cursor(0x18, 0xB8, 0);
        if (cd_archive_state.last_completed == (item_save_icon_cd_offset + 0x4B1)) {
            ring_clear_menu_selection();
            ring_menu_work.state = 0x17;
        }
        item_w44_h_clear_icon_flag();
    }
}

void item_step_save_card_exec(void) {
    s32 mc_status;

    item_draw_menu_screen_frame();
    item_draw_gem_slot_bar(0x24, 8, 0x80, 0x1D8, 2);
    item_draw_mc_slot_header("Save Data - ");

    if (ring_menu_work.step == 0) {
        McSave_InitWork(item_mc_selected_port, 0);
        effect_open_config_menu(0x11, 0);
    }
    ring_menu_work.step += 1;

    mc_status = ui_mc_save_step_dispatch();
    switch (mc_status) {
    case 1:
        ring_clear_menu_selection();
        ring_menu_work.result = -1;
        break;
    case 0:
        break;
    case -1:
        ring_clear_menu_selection();
        ring_menu_work.state = 0x16;
        item_w44_h_set_icon_flag();
        break;
    }
}

u8 *item_init_gem_shop_menu(s32 shop_idx, u8 *menu_buf) {
    s32 cursor_y;
    s32 i;
    u32 byte_idx;
    u8 *clear_cursor;

    item_cursor_pos_x = -0x80;
    item_altar_ui_flag = 0;
    cursor_y = ring_menu_work.page_index * 0x10 + 0x70;
    item_menu_icon_enabled = 1;
    item_cursor_pos_y = cursor_y;
    item_shop_active_index = shop_idx;
    ring_menu_work.frame_count = 0;
    ring_menu_work.step = 0;
    ring_menu_work.result = 0;
    item_tex_state = (ItemSaveShopTexState *)&entity_altar_craft_mode;
    item_cursor_target_x = -0x80;
    item_cursor_target_y = cursor_y;

    for (i = 5; i >= 0; i--) {
        item_altar_gem_slot_ptrs[i] = &entity_altar_gem_slots[i];
    }

    item_tex_state->fade_alpha = 0;
    item_tex_state->state = 0;
    item_tex_state->slot_state = 0;
    item_tex_state->frame_count = 0;
    item_tex_state->step = 0;
    item_tex_state->upload_active = 0;

    for (i = 0; i < 6; i++) {
        item_altar_gem_slot_ptrs[i]->active = 0;
        item_altar_gem_slot_ptrs[i]->slot_timer = 0;
    }

    item_act_c_clear_ring_slots();

    item_shop_gems_owned = 0;
    for (i = 0; i < 0x40; i++) {
        item_shop_gems_owned += magic_level_table[i];
    }

    ring_menu_buffer = (ItemSaveShopMenuBuffer *)menu_buf;
    clear_cursor = menu_buf;
    for (byte_idx = 0; byte_idx <= 0xA1FFU; byte_idx++) {
        *clear_cursor++ = 0;
    }

    ring_menu_list_entries = ring_menu_buffer->list_items;
    libdev_recalc_player_elem_stats();
    ring_build_shop_list(shop_idx);

    ring_menu_buffer->list_menu.item_count = (s16)(u16)ring_menu_entry_count;
    ring_menu_buffer->list_menu.prev_selected = 0x3E7;
    ring_menu_buffer->list_menu.pos_x = 0x20;
    ring_menu_buffer->list_menu.pos_y = 0x60;
    ring_menu_buffer->list_menu.width = 0x200;
    ring_menu_buffer->list_menu.height = 0x44;
    ring_menu_buffer->list_menu.page_rows = 5;
    ring_menu_buffer->list_menu.icon_id = 1;
    ring_menu_buffer->list_menu.flags = 0x104;
    ring_menu_buffer->list_menu.selected = 0;
    item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
    item_act_g_reset_cd_req();

    return menu_buf + 0x20000;
}
