/* Memory card initial check, directory/header slot scanning, and save/load confirmation UI. */
#include "common.h"
#include "ui/ui_mc_save_slots.h"
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

s32 mc_save_step_init_check(void) {
    s32 mc_state;

    McSave_DrawPromptBox((const s8 *)"Checking MEMORY CARD(PS2)...", 0x64, 0x12);
    if ((mc_save_work.mc_state == 0) && (McSave_RequestCardInfo() == 0)) {
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 1;
    }

    mc_state = mc_save_work.mc_state;
    if ((mc_state != 1) || (mc_save_work.sync_done == 0)) {
        return 0;
    }

    switch (mc_save_work.sync_result) {
    case 0:
        mc_save_work.info_checked = 0;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        return 1;
    case -1:
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        if (mc_save_work.info_checked == 0) {
            mc_save_work.info_checked = mc_state;
            return 0;
        }
        return 0x3E8;
    case -2:
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        switch (mc_save_work.card_type) {
        case 0:
            return 0x2710;
        case 1:
        case 3:
            return 0x4E20;
        default:
            mc_save_work.format_status = 1;
            return 0x64;
        }
    case -3:
        return 0x7D0;
    default:
        return (mc_save_work.sync_result <= -0xB) ? 0x7D0 : 0;
    }
}

s32 ui_mc_save_poll_card_info(void) {
    s32 mc_state;
    s32 sync_result;

    if ((mc_save_work.mc_state == 0) && (McSave_RequestCardInfo() == 0)) {
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 1;
    }

    mc_state = mc_save_work.mc_state;
    if ((mc_state != 1) || (mc_save_work.sync_done == 0)) {
        return -1;
    }

    sync_result = mc_save_work.sync_result;
    switch (sync_result) {
    case 0:
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0;
        return 0;
    case -1:
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        switch (mc_save_work.card_type) {
        case 0:
            return 0x7D0;
        case 1:
        case 3:
            return 0x5208;
        default:
            return 0x3E8;
        }
    case -2:
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        switch (mc_save_work.card_type) {
        case 0:
            return 0x7D0;
        case 1:
        case 3:
            return 0x5208;
        case 2:
            if (mc_save_work.current_op != 0xC8) {
                mc_save_work.format_status = mc_state;
                return 0x64;
            }
            return 0;
        default:
            return 0x5208;
        }
    case -3:
        return 0x7D0;
    default:
        if (sync_result <= -0xB) {
            return (mc_save_work.card_type == 0) ? 0x7D0 : 0x5208;
        }
        return -1;
    }
}

s32 mc_save_step_scan_slots(void) {
    char path_buf[0x80];
    char label_buf[0x80];
    s32 result = 1;
    s32 slot_idx;

    McSave_DrawPromptBox((const s8 *)"Checking MEMORY CARD(PS2)...", 0x64, 0x12);
    switch (mc_save_work.card_type) {
    case 0:
        return 0x2710;
    case 1:
    case 3:
        return 0x4E20;
    default:
        break;
    }

    if (mc_save_work.info_checked == 0) {
        s32 dir_idx;
        s32 sync_result;

        for (slot_idx = 0; slot_idx < 8; slot_idx++) {
            item_w44_h_format_label_text(slot_idx, (const s8 *)"");
        }

        if ((mc_save_work.mc_state == 0) && (McSave_RequestDir() == 0)) {
            mc_save_work.info_checked = 0;
            mc_save_work.mc_state = 0xD;
            mc_save_work.sync_done = 0;
            mc_save_work.file_count = 0;
        }

        if ((mc_save_work.mc_state != 0xD) || (mc_save_work.sync_done == 0)) {
            return 1;
        }

        sync_result = mc_save_work.sync_result;
        if (sync_result < 0) {
            switch (sync_result) {
            case -1:
                return 0x3E8;
            case -2:
                mc_save_work.format_status = 1;
                return 0x64;
            case -3:
                return 0x7D0;
            default:
                return (sync_result <= -0xB) ? 0x7D0 : 1;
            }
        }

        if ((mc_save_work.mode != 0) && (sync_result == 0)) {
            mc_save_work.file_count = sync_result;
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.active_slot = 0;
            return 0x64;
        }

        mc_save_work.file_count = sync_result;
        mc_save_work.active_slot = 0;
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0;
        for (dir_idx = 0; dir_idx < mc_save_work.file_count; dir_idx++) {
            mc_save_work.dir_to_slot[dir_idx] = -1;
        }

        for (slot_idx = 0; slot_idx < 8; slot_idx++) {
            mc_save_work.slot_to_dir[slot_idx] = -1;
            for (dir_idx = 0; dir_idx < mc_save_work.file_count; dir_idx++) {
                if ((s32)(mc_save_work.dir[dir_idx].EntryName[13] - '0') == slot_idx) {
                    mc_save_work.slot_to_dir[slot_idx] = slot_idx;
                    mc_save_work.dir_to_slot[dir_idx] = slot_idx;
                    break;
                }
            }
        }

        mc_save_work.info_checked = 1;
        mc_save_work.total_to_load = 0;
        mc_save_work.sub_step = 0;
        mc_save_work.loaded_count = 0;
        return 1;
    }

    for (slot_idx = 0; slot_idx < 8; slot_idx++) {
        s32 sync_result;

        if ((mc_save_work.slot_to_dir[slot_idx] == -1) ||
            (mc_save_work.dir_to_slot[mc_save_work.loaded_count] != slot_idx)) {
            continue;
        }

        if ((mc_save_work.info_checked >= 1) && (mc_save_work.info_checked <= 3) &&
            (mc_save_work.sub_step == (mc_save_work.info_checked - 1))) {
            s32 poll_result;

            mc_save_work.pad_0C = 0;
            poll_result = ui_mc_save_poll_card_info();
            if (poll_result == 0) {
                mc_save_work.sub_step = mc_save_work.info_checked;
                return result;
            }
            if (poll_result == -1) {
                return result;
            }
            mc_save_work.sync_done = 0;
            mc_save_work.mc_state = 0;
            return poll_result;
        }

        switch (mc_save_work.info_checked) {
        case 1:
            if (mc_save_work.mc_state == 0) {
                sprintf(path_buf, "%s%02d/icon.sys", "/BISLUS-20015", slot_idx);
                if (McSave_OpenReadFile(path_buf) == 0) {
                    mc_save_work.sync_done = 0;
                    mc_save_work.mc_state = 2;
                }
            }
            if ((mc_save_work.mc_state != 2) || (mc_save_work.sync_done == 0)) {
                break;
            }
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.info_checked = 2;
                mc_save_work.mc_fd = sync_result;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                break;
            }
            switch (sync_result) {
            case -7:
                result = 0x9C40;
                break;
            case -5:
                item_w44_h_format_label_text(slot_idx, (const s8 *)"Data Damaged.");
                break;
            case -4:
                mc_save_work.info_checked = 1;
                mc_save_work.loaded_count += 1;
                mc_save_work.total_to_load += 1;
                mc_save_work.sub_step = 0;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                item_w44_h_format_label_text(slot_idx, (const s8 *)"Data Damaged.");
                break;
            case -3:
                result = 0x7530;
                break;
            case -2:
                mc_save_work.format_status = 1;
                result = 0x64;
                break;
            default:
                if (sync_result <= -0xB) {
                    result = 0x7D0;
                }
                break;
            }
            break;

        case 2:
            if ((mc_save_work.mc_state == 0) && (McSave_ReadFile(stage_asset_buf_a, 0x104) == 0)) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 5;
            }
            if ((mc_save_work.mc_state != 5) || (mc_save_work.sync_done == 0)) {
                break;
            }
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                s32 level;
                s32 slot_num;
                s32 area_idx;

                mc_save_work.info_checked = 3;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                Memory_ZeroWords(mc_save_work.slot_headers[slot_idx], 0x11);
                Memory_CopyWords(mc_save_work.slot_headers[slot_idx], stage_asset_buf_a + 0xC0, 0x11);
                Memory_ZeroWords(label_buf, 0x20);
                slot_num = (s8)mc_save_work.slot_headers[slot_idx][0x1F] - 0x4F;
                level = (((s8)mc_save_work.slot_headers[slot_idx][0x27] - 0x4F) * 10) +
                        ((s8)mc_save_work.slot_headers[slot_idx][0x29] - 0x4F);
                area_idx = (s8)mc_save_work.slot_headers[slot_idx][0x3F];
                sprintf(label_buf, "No%1d LV%02d/%s", slot_num, level, mc_save_area_names[area_idx]);
                item_w44_h_format_label_text(slot_idx, (const s8 *)label_buf);
                break;
            }
            switch (sync_result) {
            case -1:
                result = 0x3E8;
                break;
            case -2:
                mc_save_work.format_status = 1;
                result = 0x64;
                break;
            case -4:
                item_w44_h_format_label_text(slot_idx, (const s8 *)"Data Damaged.");
                break;
            default:
                if (sync_result <= -0xB) {
                    result = 0x7D0;
                }
                break;
            }
            break;

        case 3:
            if ((mc_save_work.mc_state == 0) && (McSave_CloseFile() == 0)) {
                mc_save_work.mc_state = 3;
                mc_save_work.sync_done = 0;
            }
            if ((mc_save_work.mc_state != 3) || (mc_save_work.sync_done == 0)) {
                break;
            }
            sync_result = mc_save_work.sync_result;
            switch (sync_result) {
            case 0:
                mc_save_work.info_checked = 1;
                mc_save_work.loaded_count += 1;
                mc_save_work.total_to_load += 1;
                mc_save_work.sub_step = 0;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                break;
            case -1:
                result = 0x3E8;
                break;
            case -2:
                mc_save_work.format_status = 1;
                result = 0x64;
                break;
            case -4:
                item_w44_h_format_label_text(slot_idx, (const s8 *)"Data Damaged.");
                break;
            default:
                if (sync_result <= -0xB) {
                    result = 0x7D0;
                }
                break;
            }
            break;

        default:
            break;
        }
    }

    if (mc_save_work.total_to_load == mc_save_work.file_count) {
        mc_save_work.info_checked = 0;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        mc_save_work.sub_step = 0;
        return 2;
    }
    return result;
}

s32 mc_save_step_select_slot_init(void) {
    s32 choice;

    item_w44_h_draw_footer_icons(0);
    choice = item_w44_h_poll_menu_choice(0);
    if (choice > 0) {
        s32 slot_idx = choice - 1;

        if ((mc_save_work.mode != 0) && (mc_save_work.slot_to_dir[slot_idx] == -1)) {
            return 2;
        }
        mc_save_work.active_slot = slot_idx;
        mc_save_work.info_checked = 0;
        mc_save_work.format_status = 0;
        return 3;
    }

    return (choice == -1) ? -1 : 2;
}

s32 mc_save_step_select_slot(void) {
    s32 next_op = 3;
    s32 pulse;
    const char *prompt_title;
    s32 panel_x;
    s32 panel_w;
    s32 title_x;

    item_w44_h_draw_footer_icons(0);
    pulse = mc_save_work.frame_counter % 0x40;
    if (pulse >= 0x21) {
        pulse = 0x40 - pulse;
    }
    pulse *= 4;

    item_w44_h_poll_menu_choice(-1);
    if (mc_save_work.info_checked == 0) {
        if (mc_save_work.slot_to_dir[mc_save_work.active_slot] != -1) {
            mc_save_work.info_checked = 1;
            if (mc_save_work.mode == 0) {
                mc_save_work.format_status = 1;
            }
        }
    }

    if ((mc_save_work.info_checked != 0) && (mc_save_work.info_checked != 1)) {
        return 3;
    }

    if (mc_save_work.mode != 0) {
        panel_x = 0x78;
        panel_w = 0x14A;
        title_x = 0x86;
        prompt_title = "Load?";
    } else if (mc_save_work.info_checked == 0) {
        panel_x = 0x88;
        panel_w = 0x122;
        title_x = 0x96;
        prompt_title = "Save?";
    } else {
        panel_x = 0x80;
        panel_w = 0x136;
        title_x = 0x8E;
        prompt_title = "Overwrite?";
    }

    item_w44_h_draw_panel_default(panel_x, 0x78, panel_w, 0x20, 0xFF);
    item_act_h_draw_text_fmt_a(title_x, 0x7D, (s32)(s64)prompt_title, 0);
    effect_draw_solid_rect(0xF8, (mc_save_work.format_status * 0x10) + 0x90, 0x98, 0xC, 0x202080, pulse);

    if (mc_save_work.format_status == 0) {
        item_act_h_draw_text_fmt_a(0x114, 0x90, (s32)(s64)" Yes ", 0);
        item_act_h_draw_text_fmt_a(0x114, 0xA0, (s32)(s64)"_444 No ", 0);
    } else {
        item_act_h_draw_text_fmt_a(0x114, 0x90, (s32)(s64)"_444 Yes ", 0);
        item_act_h_draw_text_fmt_a(0x114, 0xA0, (s32)(s64)" No ", 0);
    }

    if (((pad_buttons_held.raw & PAD_UP) != 0U) && ((pad_buttons_pressed & PAD_UP) != 0)) {
        mc_save_work.format_status = (mc_save_work.format_status == 0);
    }
    if (((pad_buttons_held.raw & PAD_DOWN) != 0U) && ((pad_buttons_pressed & PAD_DOWN) != 0)) {
        mc_save_work.format_status = (mc_save_work.format_status == 0);
    }
    if (((pad_buttons_held.raw & PAD_CROSS) != 0U) && ((pad_buttons_pressed & PAD_CROSS) != 0)) {
        if (mc_save_work.format_status == 0) {
            mc_save_work.sub_step = 0;
            mc_save_work.info_checked = 0;
            next_op = 4;
        } else {
            mc_save_work.info_checked = 0;
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.sub_step = 0;
            next_op = 2;
        }
    }
    if (((pad_buttons_held.raw & PAD_CIRCLE) != 0U) && ((pad_buttons_pressed & PAD_CIRCLE) != 0)) {
        mc_save_work.info_checked = 0;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        mc_save_work.sub_step = 0;
        next_op = 2;
    }

    return next_op;
}
