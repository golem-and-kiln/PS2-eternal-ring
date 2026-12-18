/* Weapon inventory list, gameplay options, sound settings, and controller config menus. */
#include "common.h"
#include "item/item_options_menus.h"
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

static void item_draw_option_on_off_row(s32 pos_y, s8 enabled) {
    effect_draw_menu_toggle_badge(0, 0x198, pos_y, (enabled == 1) ? 0x80 : 0x30);
    effect_draw_menu_toggle_badge(1, 0x1F8, pos_y, (enabled != 0) ? 0x30 : 0x80);
}

static s32 item_calc_pulse_phase(s32 frame_count) {
    s32 pulse_phase = frame_count % 0x20;

    if (pulse_phase >= 0x10) {
        pulse_phase = 0x20 - pulse_phase;
    }
    return pulse_phase;
}

void item_step_weapon_inventory_menu(void) {
    s32 i;
    s32 menu_result;
    s32 row_offset;
    s32 panel_y;
    s8 slot_id;

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0x116, 0xA, item_menu_label_weapons);

    if (ring_menu_work.step == 0) {
        sound_w49_a_build_ring_list(0);
        ring_menu_buffer->list_menu.flags = 0x4C;
        ring_menu_buffer->list_menu.icon_id = 3;
        ring_menu_buffer->list_menu.item_count = (s16)(u16)ring_menu_entry_count;
        ring_menu_buffer->list_menu.prev_selected = 0x3E7;
        ring_menu_buffer->list_menu.pos_x = 0x10;
        ring_menu_buffer->list_menu.pos_y = 0x1C;
        ring_menu_buffer->list_menu.width = 0x120;
        ring_menu_buffer->list_menu.height = 0x88;
        ring_menu_buffer->list_menu.page_rows = 0xB;
        ring_menu_buffer->list_menu.selected = 0;

        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->names[i], ring_info_table[ring_menu_list_entries[i].slot_id].name);
        }
        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->icon_ids[i] = ring_menu_list_entries[i].quantity;
        }
        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->magic_ids[i] = ring_menu_list_entries[i].category;
        }
        item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
    }

    ring_menu_work.step += 1;
    item_draw_catalog_entry_summary(3, ring_menu_work.preview_item_id, 0x170, 0x1C, 1);
    menu_result = item_step_list_menu(&ring_menu_buffer->list_menu);
    if (menu_result == 1) {
        slot_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
        ring_menu_work.preview_item_id = slot_id;
        ring_load_category_desc(3, slot_id);
    }
    if (menu_result == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
        return;
    }

    if (menu_result == 5) {
        item_act_g_play_cancel_sfx(1);
        ring_menu_work.detail_open = (s16)(ring_menu_work.detail_open == 0);
    }
    if (ring_menu_work.detail_open == 1) {
        row_offset = (ring_menu_buffer->list_menu.selected - ring_menu_buffer->list_menu.scroll) * 0xE;
        panel_y = row_offset + 0x30;
        if (panel_y >= 0xAA) {
            panel_y = row_offset + 4;
        }
        ring_draw_shaded_quad(0x40, panel_y, 0x1A0, 0x20, 0xC0);
        item_draw_menu_window(0x40, panel_y, 0x160, 0, 0x90);
        item_draw_elem_attrib_panel(0x40, panel_y, ring_info_table[ring_menu_work.preview_item_id].attrib);
    }
}

void item_step_options_menu(void) {
    char text_buf[0x80];
    s32 dpad_dir;

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0x116, 0xA, item_menu_label_options);

    ring_menu_work.step += 1;
    if (ring_menu_work.step < 0x10) {
        item_draw_menu_window(0x280 - ring_menu_work.step * 0x26, 0x1A, 0x200, 0x60, 0x80);
        item_draw_menu_window(ring_menu_work.step * 0x26 - 0x240, 0x9A, 0x200, 0xE, 0x80);
        return;
    }

    item_draw_menu_window(0x20, 0x1A, 0x200, 0x60, 0x80);
    item_draw_menu_window(0x20, 0x9A, 0x200, 0xE, 0x80);
    item_draw_font_text_blend(0x40, 0x28, "_577Walk effect");
    item_draw_font_text_blend(0x40, 0x38, "_577DUALSHOCK Vibration");
    item_draw_font_text_blend(0x40, 0x48, "_577DUALSHOCK 2 Analog");
    if (game_work_state.pressure_mode != 0) {
        item_draw_font_text_blend(0x40, 0x58, "_577            Sensitivity");
    } else {
        item_draw_font_text_blend(0x40, 0x58, "_333            Sensitivity");
    }
    item_draw_font_text_blend(0x40, 0x68, "_577Ring Display");
    item_draw_font_text_blend(0x40, 0x78, "_577Status Gauge Visibility");

    item_draw_option_on_off_row(0x28, game_work_state.walk_effect);
    item_draw_option_on_off_row(0x38, game_work_state.rumble_enabled);
    item_draw_option_on_off_row(0x48, game_work_state.pressure_mode);

    if (game_work_state.ring_display == 0) {
        item_act_h_draw_text_fmt_b(0x198, 0x6C, "_777Not Always");
        item_act_h_draw_text_fmt_b(0x200, 0x6C, "_333Always");
    } else {
        item_act_h_draw_text_fmt_b(0x198, 0x6C, "_333Not Always");
        item_act_h_draw_text_fmt_b(0x200, 0x6C, "_777Always");
    }

    item_draw_ring_level_gauge(game_work_state.analog_sensitivity, 0x194, 0x57,
                               (game_work_state.pressure_mode == 1) ? 0x80 : 0x30);
    sprintf(text_buf, item_fmt_gauge_visibility, game_work_state.gauge_visibility, '%');
    item_draw_font_text_blend(0x198, 0x78, text_buf);

    if ((pad_buttons_held.raw & 0x4000U) != 0U && (pad_buttons_pressed & 0x4000) != 0) {
        item_act_g_play_cancel_sfx(1);
        switch (ring_menu_work.sub_state) {
        case 0:
            game_work_state.walk_effect = (s8)(game_work_state.walk_effect == 0);
            break;
        case 1:
            game_work_state.rumble_enabled = (s8)(game_work_state.rumble_enabled == 0);
            break;
        case 2:
            game_work_state.pressure_mode = (s8)(game_work_state.pressure_mode == 0);
            break;
        case 4:
            game_work_state.ring_display = (s8)(game_work_state.ring_display == 0);
            break;
        }
    } else if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
        item_act_g_play_cancel_sfx(2);
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
    } else {
        dpad_dir = item_poll_menu_repeat_input(4);
        switch (dpad_dir) {
        case 0x10:
            if (ring_menu_work.sub_state == 4 && game_work_state.pressure_mode == 0) {
                ring_menu_work.sub_state -= 2;
            } else if (ring_menu_work.sub_state != 0) {
                ring_menu_work.sub_state -= 1;
            } else {
                ring_menu_work.sub_state = 5;
            }
            item_act_a_set_cursor_target(0x1A, ring_menu_work.sub_state * 0x10 + 0x26, 4);
            item_act_g_play_cancel_sfx(3);
            break;
        case 0x40:
            if (ring_menu_work.sub_state == 2 && game_work_state.pressure_mode == 0) {
                ring_menu_work.sub_state += 2;
            } else if (ring_menu_work.sub_state == 5) {
                ring_menu_work.sub_state = 0;
            } else {
                ring_menu_work.sub_state += 1;
            }
            item_act_a_set_cursor_target(0x1A, ring_menu_work.sub_state * 0x10 + 0x26, 4);
            item_act_g_play_cancel_sfx(3);
            break;
        case 0x20:
            if (ring_menu_work.sub_state == 3) {
                if (game_work_state.analog_sensitivity != 0xF) {
                    game_work_state.analog_sensitivity += 1;
                }
                item_act_g_play_cancel_sfx(3);
            }
            if (ring_menu_work.sub_state == 5) {
                if (game_work_state.gauge_visibility != 0x5A) {
                    game_work_state.gauge_visibility += 5;
                }
                item_act_g_play_cancel_sfx(3);
            }
            break;
        case 0x80:
            if (ring_menu_work.sub_state == 3) {
                if (game_work_state.analog_sensitivity != 0) {
                    game_work_state.analog_sensitivity -= 1;
                }
                item_act_g_play_cancel_sfx(3);
            }
            if (ring_menu_work.sub_state == 5) {
                if (game_work_state.gauge_visibility != 0) {
                    game_work_state.gauge_visibility -= 5;
                }
                item_act_g_play_cancel_sfx(3);
            }
            break;
        }
    }

    switch (ring_menu_work.sub_state) {
    case 0:
        if (game_work_state.walk_effect != 0) {
            item_draw_font_text_blend(0x30, 0xA0, "_883[ON]");
            item_draw_font_text_blend(0x30, 0xAE, "Adds the up/down motion in walking.");
        } else {
            item_draw_font_text_blend(0x30, 0xA0, "_883[OFF]");
            item_draw_font_text_blend(0x30, 0xAE, "Remains level to reduce motion sickness.");
        }
        break;
    case 1:
        if (game_work_state.rumble_enabled != 0) {
            item_draw_font_text_blend(0x30, 0xA0, "_883[ON]");
            item_draw_font_text_blend(0x30, 0xAE, "Enables \"Vibration\" of DUALSHOCK.");
        } else {
            item_draw_font_text_blend(0x30, 0xA0, "_883[OFF]");
            item_draw_font_text_blend(0x30, 0xAE, "Disables \"Vibration\" of DUALSHOCK.");
        }
        break;
    case 2:
        if (game_work_state.pressure_mode != 0) {
            item_draw_font_text_blend(0x30, 0xA0, "_883[ON] _477when using DUALSHOCK 2.");
            item_draw_font_text_blend(0x30, 0xAE, "Enables button analog.");
        } else {
            item_draw_font_text_blend(0x30, 0xA0, "_883[OFF] _477when using DUALSHOCK 2.");
            item_draw_font_text_blend(0x30, 0xAE, "Disables button analog.");
        }
        break;
    case 3:
        item_draw_font_text_blend(0x30, 0xA0, "Adjusts level of button analog.");
        item_draw_font_text_blend(0x2C, 0xAE, "_883\"MIN\" gives max. at min. pressure.");
        break;
    case 4:
        if (game_work_state.ring_display != 0) {
            item_draw_font_text_blend(0x30, 0xA0, "_883[Always]");
            item_draw_font_text_blend(0x30, 0xAE, "Always shows Ring window.");
        } else {
            item_draw_font_text_blend(0x30, 0xA0, "_883[Not Always]");
            item_draw_font_text_blend(0x30, 0xAE, "Shows Ring window when button is pressed.");
        }
        break;
    case 5:
        item_draw_font_text_blend(0x30, 0xA0, "Sets visibility of gauges like \"HP\".");
        item_draw_font_text_blend(0x30, 0xAE, "_883Greater the value, the less it's visibility.");
        break;
    }
}

void item_step_sound_settings_menu(void) {
    s32 highlight_shade;
    s32 dpad_dir;
    s32 i;
    s16 cur_sub_state;

    highlight_shade = item_calc_pulse_phase(ring_menu_work.frame_count) * 4 + 0x60;
    item_draw_menu_screen_frame();
    item_draw_menu_bar(0xB0, 8, 0x80, 0xC0, 1);
    item_draw_font_text_blend(0xEC, 0xA, "Sound Settings");

    ring_menu_work.step += 1;
    if (ring_menu_work.step < 0x10) {
        item_draw_menu_window(0x280 - ring_menu_work.step * 0x26, 0x1A, 0x200, 0x60, 0x80);
        item_draw_menu_window(ring_menu_work.step * 0x26 - 0x240, 0x9A, 0x200, 0xE, 0x80);
        return;
    }

    item_draw_menu_window(0x20, 0x1A, 0x200, 0x60, 0x80);
    item_draw_menu_window(0x20, 0x9A, 0x200, 0xE, 0x80);
    item_draw_font_text_blend(0x40, 0x2C, "Output Settings");
    item_draw_font_text_blend(0x40, 0x40, "BGM Volume");
    item_draw_font_text_blend(0x40, 0x54, "Sound-Effect Volume");

    if (game_work_state.sound_mono == 0) {
        item_draw_dual_option_labels(0x140, 0x2A, highlight_shade, 0x30);
    } else if (game_work_state.sound_mono == 1) {
        item_draw_dual_option_labels(0x140, 0x2A, 0x30, highlight_shade);
    }

    for (i = 0; i < 2; i++) {
        item_draw_ring_meter_bar(i, 0x140, i * 0x14 + 0x40, game_work_state.sound_volumes[i]);
    }

    if ((pad_buttons_held.raw & 0x4000U) != 0U && (pad_buttons_pressed & 0x4000) != 0 &&
        ring_menu_work.sub_state == 0) {
        game_work_state.sound_mono = (u8)(game_work_state.sound_mono == 0);
        if (game_work_state.sound_mono == 0) {
            SoundDriver_SetStereo();
        } else {
            SoundDriver_SetMono();
        }
    } else if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
        item_act_g_play_cancel_sfx(2);
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
    } else {
        dpad_dir = item_poll_menu_repeat_input(4);
        switch (dpad_dir) {
        case 0x10:
            if (ring_menu_work.sub_state != 0) {
                ring_menu_work.sub_state -= 1;
            } else {
                ring_menu_work.sub_state = 2;
            }
            item_act_a_set_cursor_target(0x1A, ring_menu_work.sub_state * 0x14 + 0x2A, 4);
            item_act_g_play_cancel_sfx(3);
            break;
        case 0x40:
            if (ring_menu_work.sub_state == 2) {
                ring_menu_work.sub_state = 0;
            } else {
                ring_menu_work.sub_state += 1;
            }
            item_act_a_set_cursor_target(0x1A, ring_menu_work.sub_state * 0x14 + 0x2A, 4);
            item_act_g_play_cancel_sfx(3);
            break;
        case 0x20:
            cur_sub_state = ring_menu_work.sub_state;
            if (cur_sub_state > 0) {
                if (game_work_state.sound_volumes[cur_sub_state - 1] < 0x20U) {
                    game_work_state.sound_volumes[cur_sub_state - 1] += 1;
                }
                item_act_g_play_cancel_sfx(4);
                if (cur_sub_state == 1) {
                    item_apply_bgm_fade_volume();
                }
            }
            break;
        case 0x80:
            cur_sub_state = ring_menu_work.sub_state;
            if (cur_sub_state > 0) {
                if (game_work_state.sound_volumes[cur_sub_state - 1] != 0) {
                    game_work_state.sound_volumes[cur_sub_state - 1] -= 1;
                }
                item_act_g_play_cancel_sfx(4);
                if (cur_sub_state == 1) {
                    item_apply_bgm_fade_volume();
                }
            }
            break;
        }
    }

    switch (ring_menu_work.sub_state) {
    case 0:
        if (game_work_state.sound_mono != 0) {
            item_draw_font_text_blend(0x30, 0xA0, "_883[Mono]");
            item_draw_font_text_blend(0x30, 0xAE, "Outputs BGM/effects in mono.");
        } else {
            item_draw_font_text_blend(0x30, 0xA0, "_883[Stereo]");
            item_draw_font_text_blend(0x30, 0xAE, "Outputs BGM/effects in stereo.");
        }
        break;
    case 1:
        item_draw_font_text_blend(0x30, 0xA0, "_883[BGM Volume]");
        item_draw_font_text_blend(0x30, 0xAE, "Adjusts BGM volume.");
        break;
    case 2:
        item_draw_font_text_blend(0x30, 0xA0, "_883[Sound-Effect Volume]");
        item_draw_font_text_blend(0x30, 0xAE, "Adjusts sound-effect volume.");
        break;
    }
}

void item_step_controller_config_menu(void) {
    s32 arrow_scale;
    u8 ctrl_type;

    ctrl_type = game_work_state.ctrl_type;
    arrow_scale = item_calc_pulse_phase(ring_menu_work.frame_count) * 0xC + 0x60;

    item_draw_menu_screen_frame();
    item_draw_menu_bar(0x88, 8, 0x80, 0x110, 1);
    item_draw_font_text_blend(0xB0, 0xA, "Controller Configuration");
    item_draw_gem_slot_bar(0x58, 0x20, 0x80, 0x170, 2);
    item_draw_font_text_blend(0x11C, 0x22, item_ctrl_type_names[ctrl_type]);

    if (ctrl_type != 0) {
        item_draw_small_font_text(0x40, 0x24, item_arrow_glyph_left, 0, arrow_scale);
    }
    if (ctrl_type != 3) {
        item_draw_small_font_text(0x230, 0x24, sound_stat_arrow_glyph, 0, arrow_scale);
    }

    if (ring_menu_work.sub_state == 0) {
        ring_load_magic_desc(ctrl_type);
        ring_menu_work.sub_state = 1;
        return;
    }

    item_draw_magic_preview(ctrl_type);
    if ((pad_buttons_held.raw & 0x20U) != 0U && (pad_buttons_pressed & 0x20) != 0 && ctrl_type != 3) {
        ring_menu_work.sub_state = 0;
        game_work_state.ctrl_type += 1;
    } else if ((pad_buttons_held.raw & 0x80U) != 0U && (pad_buttons_pressed & 0x80) != 0 && ctrl_type != 0) {
        ring_menu_work.sub_state = 0;
        game_work_state.ctrl_type -= 1;
    } else if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
        item_act_g_play_cancel_sfx(2);
        ring_clear_menu_selection();
        game_loop_c_set_render_masks();
        ring_menu_work.state = 1;
    }
}
