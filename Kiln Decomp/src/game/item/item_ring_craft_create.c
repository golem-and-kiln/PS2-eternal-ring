/* Ring crafting altar creation menu flow and crafted ring swap completion. */
#include "common.h"
#include "item/item_ring_craft_create.h"
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

void item_ring_craft_step_create(void) {
    s32 slot_x[6] = { 0x30, 0x10, 0x30, 0x160, 0x180, 0x160 };
    s32 slot_y[6] = { 0x4C, 0x6E, 0x90, 0x4C, 0x6E, 0x90 };
    char level_buf[0x20];
    s32 side_counts[2];
    s32 pulse_phase;
    s32 pulse_alpha;
    s32 i;
    s16 menu_choice;
    s32 selected_id;
    s32 draw_x;
    s16 cur_step;
    s16 cur_sub_state;
    s32 slot_alpha;
    s32 name_color;
    s32 level_color;
    u8 magic_id;
    s32 magic_off;
    s32 selected_slot;
    s32 dpad_dir;
    u8 old_magic_id;
    u8 new_magic_id;
    s32 crafted_ring_id;

    rand();
    pulse_phase = item_ring_craft_frame_count % 0x20;
    if (pulse_phase < 0x10) {
        pulse_alpha = pulse_phase;
    } else {
        pulse_alpha = 0x20 - pulse_phase;
    }
    pulse_alpha = pulse_alpha * 3 + 0x78;

    item_draw_menu_bar(0xC8, 0xA, 0x80, effect_config_menus[0x14].width, 0);
    item_draw_font_text_blend(0xE4, 0xC, effect_config_menus[0x14].labels[0]);
    item_draw_menu_window(0x80, 0xB8, 0x140, 0, 0x50);

    switch (item_tex_state->sub_state) {
    case 0:
        item_act_d_draw_page_tabs(0, 0);
        if (item_tex_state->sub_step == 0) {
            ring_build_filtered_list(0, 0);
            ring_menu_buffer->list_menu.flags = 4;
            ring_menu_buffer->list_menu.icon_id = 1;
            ring_menu_buffer->list_menu.item_count = (u16)ring_menu_entry_count;
            ring_menu_buffer->list_menu.prev_selected = 0x3E7;
            ring_menu_buffer->list_menu.pos_x = 0x90;
            ring_menu_buffer->list_menu.pos_y = 0x20;
            ring_menu_buffer->list_menu.width = 0x120;
            ring_menu_buffer->list_menu.height = 0x70;
            ring_menu_buffer->list_menu.page_rows = 9;
            ring_menu_buffer->list_menu.selected = 0;
            for (i = 0; i < ring_menu_entry_count; i++) {
                strcpy(ring_menu_buffer->names[i],
                       (const char *)(spell_entry_table + (ring_menu_list_entries[i].slot_id << 8) + 0x40));
            }
            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->icon_ids[i] = ring_menu_list_entries[i].quantity;
            }
            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->magic_ids[i] = ring_menu_list_entries[i].category;
            }
            item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
            item_tex_state->sub_step++;
        }
        menu_choice = item_step_list_menu(&ring_menu_buffer->list_menu);
        if (menu_choice == 2) {
            selected_id = ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
            item_tex_state->upload_active = 1;
            item_tex_state->base_ring_id = selected_id;
            ring_upload_64x64_texture(0x2740,
                                      item_tex_state->icon_tex_buf + (((selected_id != 0x7F) ? selected_id : 0) << 14));
            item_tex_state->sub_state = 1;
            item_tex_state->sub_step = 0;
        } else if (menu_choice == 9) {
            item_tex_state->state = 0;
            item_act_c_clear_ring_slots();
        }
        break;
    case 1:
        for (i = 0; i < 6; i++) {
            item_draw_gem_slot_bar(
                ((slot_x[i] - 0xF0) * item_tex_state->sub_step) / 16 + 0xF0,
                ((slot_y[i] - 0x60) * item_tex_state->sub_step) / 16 + 0x60,
                item_tex_state->sub_step * 2,
                0x60,
                i / 3);
        }
        item_tex_state->sub_step++;
        if (item_tex_state->sub_step >= 0x11) {
            item_tex_state->sub_step = 0;
            item_tex_state->sub_state = 2;
        }
        break;
    case 10:
        for (i = 0; i < 6; i++) {
            if (i < 3) {
                draw_x = slot_x[i] - item_tex_state->sub_step * 0x10;
            } else {
                draw_x = slot_x[i] + item_tex_state->sub_step * 0x10;
            }
            item_draw_gem_slot_bar(draw_x, slot_y[i], 0x20, 0x60, i / 3);
        }
        item_tex_state->sub_step++;
        if (item_tex_state->sub_step >= 0x11) {
            item_tex_state->sub_step = 0;
            item_tex_state->sub_state = 0;
        }
        break;
    default:
        side_counts[0] = 0;
        side_counts[1] = 0;
        for (i = 0; i < 6; i++) {
            cur_step = item_tex_state->step;
            cur_sub_state = item_tex_state->sub_state;
            slot_alpha = 0x20;
            if (cur_step == i) {
                if (cur_sub_state == 8) {
                    slot_alpha = 0x20;
                } else if (cur_sub_state == 9) {
                    slot_alpha = 0x60;
                } else {
                    slot_alpha = pulse_alpha;
                }
            }
            name_color = 0x444;
            if (cur_step == i && cur_sub_state != 8) {
                name_color = 0x777;
            }
            level_color = 0x441;
            if (cur_step == i && cur_sub_state != 8) {
                level_color = 0x772;
            }
            item_draw_gem_slot_bar(slot_x[i], slot_y[i], slot_alpha, 0x90, i / 3);
            magic_id = item_altar_gem_slot_ptrs[i]->magic_id;
            if (magic_id != 0) {
                magic_off = magic_id << 7;
                item_act_h_draw_text_fmt_c(slot_x[i] + 0x1E, slot_y[i] + 3,
                                           (s32)(s64)(magic_info_table + magic_off + 4), name_color);
                sprintf(level_buf, "_%03x%s", level_color,
                        (const char *)item_magic_level_labels[(s32)*(s8 *)(magic_info_table + magic_off + 1)]);
                item_act_h_draw_text_fmt_b(slot_x[i] + 0xAC, slot_y[i] + 3, (s32)(s64)level_buf, 0);
                side_counts[i / 3]++;
            }
        }

        switch (item_tex_state->sub_state) {
        case 2:
            selected_slot = item_tex_state->step;
            item_act_d_draw_page_tabs(1, (side_counts[0] != 0) ? (side_counts[1] != 0) : 0);
            if ((pad_buttons_held.raw & 0x1000U) != 0U && (pad_buttons_pressed & 0x1000) != 0) {
                for (i = 0; i < 6; i++) {
                    magic_id = item_altar_gem_slot_ptrs[i]->magic_id;
                    if (magic_id != 0) {
                        magic_level_table[magic_id]++;
                        item_altar_gem_slot_ptrs[i]->magic_id = 0;
                    }
                }
                item_act_g_play_cancel_sfx(1);
            } else if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
                item_act_g_play_cancel_sfx(2);
                item_tex_state->sub_state = 8;
                item_tex_state->sub_step = 0;
            } else if ((pad_buttons_held.raw & 0x4000U) != 0U && (pad_buttons_pressed & 0x4000) != 0) {
                item_act_g_play_cancel_sfx(1);
                item_tex_state->sub_state = 3;
                item_tex_state->sub_step = 0;
            } else if ((pad_buttons_held.raw & 0x8000U) != 0U && (pad_buttons_pressed & 0x8000) != 0) {
                if (side_counts[0] != 0 && side_counts[1] != 0) {
                    item_act_g_play_cancel_sfx(1);
                    item_tex_state->sub_state = 9;
                    item_tex_state->sub_step = 0;
                }
            } else {
                switch (item_poll_menu_repeat_input(0xC)) {
                case 0x20:
                case 0x80:
                    item_act_g_play_cancel_sfx(4);
                    item_tex_state->step = (s16)((selected_slot + 3) % 6);
                    break;
                case 0x40:
                    item_act_g_play_cancel_sfx(4);
                    if (selected_slot < 3) {
                        item_tex_state->step++;
                        if (item_tex_state->step >= 3) {
                            item_tex_state->step = 0;
                        }
                    } else {
                        item_tex_state->step++;
                        if (item_tex_state->step >= 6) {
                            item_tex_state->step = 3;
                        }
                    }
                    break;
                case 0x10:
                    item_act_g_play_cancel_sfx(4);
                    if (selected_slot < 3) {
                        item_tex_state->step--;
                        if (item_tex_state->step < 0) {
                            item_tex_state->step = 2;
                        }
                    } else {
                        item_tex_state->step--;
                        if (item_tex_state->step < 3) {
                            item_tex_state->step = 5;
                        }
                    }
                    break;
                default:
                    break;
                }
            }
            break;
        case 3:
            item_act_d_draw_page_tabs(2, 0);
            if (item_tex_state->sub_step == 0) {
                ring_build_magic_list();
                ring_menu_buffer->list_menu.flags = 0x444;
                ring_menu_buffer->list_menu.icon_id = 1;
                ring_menu_buffer->list_menu.item_count = (u16)ring_menu_entry_count;
                ring_menu_buffer->list_menu.prev_selected = 0x3E7;
                ring_menu_buffer->list_menu.pos_x = 0x80;
                ring_menu_buffer->list_menu.pos_y = 0x20;
                ring_menu_buffer->list_menu.width = 0x140;
                ring_menu_buffer->list_menu.height = 0x70;
                ring_menu_buffer->list_menu.page_rows = 9;
                ring_menu_buffer->list_menu.selected = 0;
                for (i = 0; i < ring_menu_entry_count; i++) {
                    strcpy(ring_menu_buffer->names[i],
                           (const char *)(magic_info_table + (ring_menu_list_entries[i].slot_id << 7) + 4));
                }
                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->icon_ids[i] = ring_menu_list_entries[i].quantity;
                }
                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->magic_ids[i] = ring_menu_list_entries[i].category;
                }
                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->categories[i] = (u8)ring_menu_list_entries[i].slot_id;
                }
                item_act_c_reset_list_menu(&ring_menu_buffer->list_menu);
                item_tex_state->sub_step++;
            }
            menu_choice = item_step_list_menu(&ring_menu_buffer->list_menu);
            if (menu_choice == 2) {
                old_magic_id = item_altar_gem_slot_ptrs[item_tex_state->step]->magic_id;
                if (old_magic_id != 0) {
                    magic_level_table[old_magic_id]++;
                }
                new_magic_id = (u8)ring_menu_list_entries[ring_menu_buffer->list_menu.selected].slot_id;
                item_altar_gem_slot_ptrs[item_tex_state->step]->magic_id = new_magic_id;
                item_altar_gem_slot_ptrs[item_tex_state->step]->slot_timer = 0;
                magic_level_table[new_magic_id]--;
                item_tex_state->sub_step = 0;
                item_tex_state->sub_state = 2;
            } else if (menu_choice == 9) {
                item_tex_state->sub_state = 2;
                item_tex_state->sub_step = 0;
            }
            break;
        case 8:
            item_draw_menu_window(0xA0, 0x28, 0x100, 0, 0x80);
            item_draw_font_text_blend(0xCE, 0x32, (s8 *)"Cancel Combination.");
            item_draw_gem_slot_bar(0xF0, 0x68, (item_tex_state->sub_step == 0) ? 0x80 : 0x30, 0x40, 2);
            item_draw_gem_slot_bar(0xF0, 0x7C, (item_tex_state->sub_step != 1) ? 0x30 : 0x80, 0x40, 2);
            if (item_tex_state->sub_step == 0) {
                item_draw_font_text_blend(0x12E, 0x6A, (s8 *)"_666Yes");
                item_draw_font_text_blend(0x128, 0x7E, (s8 *)"_333Back");
                item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(s64)"Return to Top Menu.", 0);
            } else {
                item_draw_font_text_blend(0x12E, 0x6A, (s8 *)"_333Yes");
                item_draw_font_text_blend(0x128, 0x7E, (s8 *)"_666Back");
                item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(s64)"Return to Combination.", 0);
            }
            if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
                item_tex_state->sub_state = 2;
                item_tex_state->sub_step = 0;
                item_act_g_play_cancel_sfx(2);
            } else if ((pad_buttons_held.raw & 0x4000U) != 0U && (pad_buttons_pressed & 0x4000) != 0) {
                if (item_tex_state->sub_step == 1) {
                    item_act_g_play_cancel_sfx(1);
                    item_tex_state->sub_state = 2;
                    item_tex_state->sub_step = 0;
                } else {
                    item_act_g_play_cancel_sfx(2);
                    for (i = 0; i < 6; i++) {
                        magic_id = item_altar_gem_slot_ptrs[i]->magic_id;
                        if (magic_id != 0) {
                            magic_level_table[magic_id]++;
                        }
                    }
                    item_tex_state->state = 0;
                    item_act_d_reset_menu_slots();
                    item_act_c_clear_ring_slots();
                    item_tex_state->upload_active = 0;
                }
            } else {
                dpad_dir = item_poll_menu_repeat_input(0xC);
                if (dpad_dir == 0x10 || dpad_dir == 0x40) {
                    item_tex_state->sub_step = (s16)(item_tex_state->sub_step == 0);
                }
            }
            break;
        case 9:
            item_draw_menu_window(0xA0, 0x28, 0x100, 0, 0x80);
            item_draw_font_text_blend(0xDA, 0x32, (s8 *)"Is this thy wish?");
            item_draw_gem_slot_bar(0xF0, 0x68, (item_tex_state->sub_step == 0) ? pulse_alpha : 0x30, 0x40, 2);
            item_draw_gem_slot_bar(0xF0, 0x7C, (item_tex_state->sub_step != 1) ? 0x30 : pulse_alpha, 0x40, 2);
            if (item_tex_state->sub_step == 0) {
                item_draw_font_text_blend(0x116, 0x6A, (s8 *)"_666Combine");
                item_draw_font_text_blend(0x128, 0x7E, (s8 *)"_333Back");
                item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(s64)"Create Magic Ring.", 0);
            } else {
                item_draw_font_text_blend(0x116, 0x6A, (s8 *)"_333Combine");
                item_draw_font_text_blend(0x128, 0x7E, (s8 *)"_666Back");
                item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(s64)"Return to combination.", 0);
            }
            if ((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) {
                item_tex_state->sub_state = 2;
                item_tex_state->sub_step = 0;
                item_act_g_play_cancel_sfx(2);
            } else if ((pad_buttons_held.raw & 0x4000U) != 0U && (pad_buttons_pressed & 0x4000) != 0) {
                if (item_tex_state->sub_step != 0) {
                    item_act_g_play_cancel_sfx(2);
                    item_tex_state->sub_state = 2;
                    item_tex_state->sub_step = 0;
                } else {
                    item_act_g_play_cancel_sfx(1);
                    crafted_ring_id = libdev_craft_ring(item_altar_gem_slot_ptrs);
                    item_tex_state->state = 0xA;
                    item_tex_state->crafted_ring_id = crafted_ring_id;
                    item_act_c_clear_ring_slots();
                    for (i = 0; i < 6; i++) {
                        item_altar_gem_slot_ptrs[i]->slot_timer = 0;
                    }
                    libdev_spawn_script_vm(0x1BBC, 0);
                }
            } else {
                dpad_dir = item_poll_menu_repeat_input(0xC);
                if (dpad_dir == 0x10 || dpad_dir == 0x40) {
                    item_tex_state->sub_step = (s16)(item_tex_state->sub_step == 0);
                    item_act_g_play_cancel_sfx(3);
                }
            }
            break;
        default:
            break;
        }
        break;
    }
}

void item_ring_craft_step_swap(void) {
    char text_buf[0x90];
    s32 i;
    s16 sub_state;

    sub_state = item_tex_state->sub_state;
    switch (sub_state) {
    case 0:
        if (item_tex_state->fade_alpha > 0) {
            item_tex_state->fade_alpha -= 5;
        }
        break;
    case 1:
        ring_owned_counts[item_tex_state->base_ring_id]--;
        ring_owned_counts[item_tex_state->crafted_ring_id]++;
        game_work_state.ring_discovered_mask[item_tex_state->crafted_ring_id >> 5] |=
            1U << (item_tex_state->crafted_ring_id & 0x1F);
        for (i = 0; i < 5; i++) {
            if (item_tex_state->base_ring_id == game_work_state.equipped_rings[i]) {
                game_work_state.equipped_rings[i] = (u8)item_tex_state->crafted_ring_id;
                libdev_recalc_player_elem_stats();
                break;
            }
        }
        item_tex_state->sub_step = 0;
        item_tex_state->sub_state++;
        break;
    case 2:
        item_draw_menu_window(0x60, 0xAC, 0x180, 0xC, 0x80);
        sprintf(text_buf, "_883%s",
                (const char *)(spell_entry_table + (item_tex_state->crafted_ring_id << 8) + 0x40));
        item_act_h_draw_text_fmt_a(0x70, 0xB2, (s32)(s64)text_buf, 0);
        item_draw_font_text_blend(
            (s32)strlen((const char *)(spell_entry_table + (item_tex_state->crafted_ring_id << 8) + 0x40)) * 0xC + 0x7C,
            0xB2, (s8 *)"acquired.");
        effect_emit_a_draw_element_icon(1, 0x1A0, 0xC4, 0x80, 0x80);
        item_draw_font_text_blend(0x1C0, 0xC5, (s8 *)"_777OK");
        if (((pad_buttons_held.raw & 0x2000U) != 0U && (pad_buttons_pressed & 0x2000) != 0) ||
            ((pad_buttons_held.raw & 0x4000U) != 0U && (pad_buttons_pressed & 0x4000) != 0)) {
            item_act_g_play_cancel_sfx(2);
            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
            item_tex_state->state = 0;
            item_tex_state->upload_active = 0;
        }
        break;
    default:
        break;
    }
}
