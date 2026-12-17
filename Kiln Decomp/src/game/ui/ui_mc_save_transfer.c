/* Memory card slot directory creation, save/load file transfer steps, and unformatted-card prompt. */
#include "common.h"
#include "ui/ui_mc_save_transfer.h"
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static s32 ui_mc_save_poll_step(s32 expected_step) {
    s32 poll_result;

    mc_save_work.pad_0C = 0;
    poll_result = ui_mc_save_poll_card_info();
    if (poll_result == 0) {
        mc_save_work.sub_step = expected_step + 1;
        return 4;
    }
    if (poll_result == -1) {
        return 4;
    }
    mc_save_work.sync_done = 0;
    mc_save_work.mc_state = 0;
    return poll_result;
}

static s32 ui_mc_save_map_sync_error(s32 sync_result, s32 unformatted_op, s32 is_open_op, s32 allow_retry,
                                     s32 allow_no_space) {
    switch (sync_result) {
    case -1:
        return (allow_retry != 0) ? 0x3E8 : 4;
    case -2:
        if (unformatted_op == 0x64) {
            mc_save_work.format_status = 1;
        }
        return unformatted_op;
    case -3:
        return (allow_no_space != 0) ? 0x7530 : 4;
    case -4:
        return 0x9C40;
    case -5:
    case -7:
        return (is_open_op != 0) ? 0x9C40 : 4;
    default:
        return (sync_result <= -0xB) ? 0x7D0 : 4;
    }
}

static s32 ui_mc_save_resolve_slot_index(void) {
    s32 slot_idx = mc_save_work.active_slot;

    if (mc_save_work.slot_to_dir[slot_idx] == -1) {
        mc_save_work.slot_to_dir[slot_idx] = slot_idx;
    }
    return mc_save_work.slot_to_dir[mc_save_work.active_slot];
}

s32 ui_mc_save_create_slot_dir(void) {
    char dir_path[0x80];

    if (mc_save_work.slot_to_dir[mc_save_work.active_slot] == -1) {
        sprintf(dir_path, "%s%02d", "/BISLUS-20015", mc_save_work.active_slot);
        return sceMcMkdir(mc_save_work.port, mc_save_work.slot, dir_path);
    }
    return 0;
}

s32 mc_save_step_save_slot(void) {
    char path_buf[0x80];
    s32 sync_result;

    item_w44_h_draw_panel_default(0x40, 0x64, 0x1CC, 0xC, 0xFF);
    item_act_h_draw_text_fmt_a(0xF4, 0x6E, (s32)(s64)"Saving...", 0);
    item_act_h_draw_text_fmt_a(0x60, 0x7A, (s32)(s64)"Please do not remove MEMORY CARD(PS2).", 0);

    if (mc_save_work.info_checked == 0) {
        if (mc_save_work.sub_step == 0) {
            return ui_mc_save_poll_step(0);
        }
        if (mc_save_work.mc_state == 0) {
            if (mc_save_work.slot_to_dir[mc_save_work.active_slot] != -1) {
                mc_save_work.info_checked = 1;
            } else {
                if (mc_save_work.free_blocks < 0x64) {
                    return 0x7530;
                }
                if (ui_mc_save_create_slot_dir() == 0) {
                    mc_save_work.sync_done = 0;
                    mc_save_work.mc_state = 0xB;
                }
            }
        }
        if (mc_save_work.info_checked == 0) {
            if ((mc_save_work.mc_state == 0xB) && (mc_save_work.sync_done != 0)) {
                sync_result = mc_save_work.sync_result;
                if (sync_result == 0) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.info_checked = 1;
                    mc_save_work.sync_done = 0;
                } else {
                    return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 0, 1);
                }
            }
            return 4;
        }
    }

    switch (mc_save_work.info_checked) {
    case 1:
        if (mc_save_work.sub_step == 1) {
            return ui_mc_save_poll_step(1);
        }
        if (mc_save_work.mc_state == 0) {
            sprintf(path_buf, "%s%02d/%s", "/BISLUS-20015", ui_mc_save_resolve_slot_index(), "ETERNAL.ICO");
            if (McSave_OpenWriteFile(path_buf) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 2;
            }
        }
        if ((mc_save_work.mc_state == 2) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_fd = sync_result;
                mc_save_work.info_checked = 2;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 1, 0, 1);
            }
        }
        break;

    case 2:
        if (mc_save_work.sub_step == 2) {
            return ui_mc_save_poll_step(2);
        }
        if (mc_save_work.mc_state == 0) {
            McSave_CallbackStubA();
            if (McSave_WriteFile(stage_asset_buf_c, 0x9120) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 6;
            }
        }
        if ((mc_save_work.mc_state == 6) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_state = 0;
                mc_save_work.info_checked = 3;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 1, 1);
            }
        }
        break;

    case 3:
        if (mc_save_work.sub_step == 3) {
            return ui_mc_save_poll_step(3);
        }
        if ((mc_save_work.mc_state == 0) && (McSave_CloseFile() == 0)) {
            mc_save_work.mc_state = 3;
            mc_save_work.sync_done = 0;
        }
        if ((mc_save_work.mc_state == 3) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result == 0) {
                mc_save_work.mc_state = 0;
                mc_save_work.info_checked = 4;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 1, 0);
            }
        }
        break;

    case 4:
        if (mc_save_work.sub_step == 4) {
            return ui_mc_save_poll_step(4);
        }
        if (mc_save_work.mc_state == 0) {
            sprintf(path_buf, "%s%02d/icon.sys", "/BISLUS-20015",
                    mc_save_work.slot_to_dir[mc_save_work.active_slot]);
            if (McSave_OpenWriteFile(path_buf) == 0) {
                mc_save_work.mc_state = 2;
                mc_save_work.sync_done = 0;
            }
        }
        if ((mc_save_work.mc_state == 2) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_fd = sync_result;
                mc_save_work.info_checked = 5;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 1, 0, 1);
            }
        }
        break;

    case 5:
        if (mc_save_work.sub_step == 5) {
            return ui_mc_save_poll_step(5);
        }
        if (mc_save_work.mc_state == 0) {
            save_build_mc_icon_sys();
            if (McSave_WriteFile(stage_asset_buf_a, 0x3D0) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 6;
            }
        }
        if ((mc_save_work.mc_state == 6) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.info_checked = 6;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 1, 1);
            }
        }
        break;

    case 6:
        if (mc_save_work.sub_step == 6) {
            return ui_mc_save_poll_step(6);
        }
        if ((mc_save_work.mc_state == 0) && (McSave_CloseFile() == 0)) {
            mc_save_work.mc_state = 3;
            mc_save_work.sync_done = 0;
        }
        if ((mc_save_work.mc_state == 3) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result == 0) {
                mc_save_work.info_checked = 7;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 1, 0);
            }
        }
        break;

    case 7: {
        s32 slot_dir;

        if (mc_save_work.sub_step == 7) {
            return ui_mc_save_poll_step(7);
        }
        if (mc_save_work.mc_state == 0) {
            slot_dir = mc_save_work.slot_to_dir[mc_save_work.active_slot];
            sprintf(path_buf, "%s%02d%s%02d", "/BISLUS-20015", slot_dir, "/BISLUS-20015", slot_dir);
            if (McSave_OpenWriteFile(path_buf) == 0) {
                mc_save_work.mc_state = 2;
                mc_save_work.sync_done = 0;
            }
        }
        if ((mc_save_work.mc_state == 2) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_fd = sync_result;
                mc_save_work.info_checked = 8;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 1, 0, 1);
            }
        }
        break;
    }

    case 8:
        if (mc_save_work.sub_step == 8) {
            return ui_mc_save_poll_step(8);
        }
        if (mc_save_work.mc_state == 0) {
            save_pack_game_state_buffer();
            if (McSave_WriteFile(stage_asset_buf_a, 0xE800) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 6;
            }
        }
        if ((mc_save_work.mc_state == 6) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_state = 0;
                mc_save_work.info_checked = 9;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 1, 1);
            }
        }
        break;

    case 9:
        if (mc_save_work.sub_step == 9) {
            return ui_mc_save_poll_step(9);
        }
        if ((mc_save_work.mc_state == 0) && (McSave_CloseFile() == 0)) {
            mc_save_work.mc_state = 3;
            mc_save_work.sync_done = 0;
        }
        if ((mc_save_work.mc_state == 3) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result == 0) {
                return -2;
            }
            return ui_mc_save_map_sync_error(sync_result, 0x64, 0, 1, 0);
        }
        break;

    default:
        break;
    }

    return 4;
}

s32 mc_save_step_load_slot(void) {
    char path_buf[0x80];
    s32 sync_result;

    item_w44_h_draw_panel_default(0x40, 0x64, 0x1CC, 0xC, 0xFF);
    item_act_h_draw_text_fmt_a(0xF4, 0x6E, (s32)(s64)"Loading...", 0);
    item_act_h_draw_text_fmt_a(0x60, 0x7A, (s32)(s64)"Please do not remove MEMORY CARD(PS2).", 0);

    switch (mc_save_work.info_checked) {
    case 0:
        if (mc_save_work.sub_step == 0) {
            return ui_mc_save_poll_step(0);
        }
        if (mc_save_work.mc_state == 0) {
            s32 slot_dir = ui_mc_save_resolve_slot_index();

            sprintf(path_buf, "%s%02d%s%02d", "/BISLUS-20015", slot_dir, "/BISLUS-20015", slot_dir);
            if (McSave_OpenReadFile(path_buf) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 2;
            }
        }
        if ((mc_save_work.mc_state == 2) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_fd = sync_result;
                mc_save_work.info_checked = 1;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x3E8, 1, 0, 1);
            }
        }
        break;

    case 1:
        if (mc_save_work.sub_step == 1) {
            return ui_mc_save_poll_step(1);
        }
        if (mc_save_work.mc_state == 0) {
            Memory_ZeroWords(stage_asset_buf_a, 0x3A00);
            if (McSave_ReadFile(stage_asset_buf_a, 0xE800) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 5;
            }
        }
        if ((mc_save_work.mc_state == 5) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result >= 0) {
                mc_save_work.mc_state = 0;
                mc_save_work.info_checked = 2;
                mc_save_work.sync_done = 0;
            } else {
                return ui_mc_save_map_sync_error(sync_result, 0x3E8, 0, 1, 1);
            }
        }
        break;

    case 2:
        if (mc_save_work.sub_step == 2) {
            return ui_mc_save_poll_step(2);
        }
        if ((mc_save_work.mc_state == 0) && (McSave_CloseFile() == 0)) {
            mc_save_work.sync_done = 0;
            mc_save_work.mc_state = 3;
        }
        if ((mc_save_work.mc_state == 3) && (mc_save_work.sync_done != 0)) {
            sync_result = mc_save_work.sync_result;
            if (sync_result == 0) {
                s32 unpack_err;

                FlushCache(0);
                mc_save_work.info_checked = 0;
                unpack_err = SaveData_UnpackBuffer();
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                return (unpack_err != 0) ? 0xFA0 : -2;
            }
            return ui_mc_save_map_sync_error(sync_result, 4, 0, 1, 0);
        }
        break;

    default:
        break;
    }

    return 4;
}

s32 mc_save_step_confirm_overwrite(void) {
    s32 pulse;
    s32 next_op;

    pulse = mc_save_work.frame_counter % 0x40;
    if (pulse >= 0x21) {
        pulse = 0x40 - pulse;
    }

    item_w44_h_draw_footer_icons(0);
    item_w44_h_draw_panel_default(0x32, 0x64, 0x1E0, 0x24, 0xFF);
    item_act_h_draw_text_fmt_a(0x68, 0x69, (s32)(s64)"MEMORY CARD(PS2) is not formatted.", 0);
    item_act_h_draw_text_fmt_a(0xAC, 0x75, (s32)(s64)"Do you wish to format?", 0);
    effect_draw_solid_rect(0xF0, (mc_save_work.format_status * 0xE) + 0x86, 0x98, 0xC, 0x202080, pulse * 4);

    if (mc_save_work.format_status == 0) {
        item_act_h_draw_text_fmt_a(0x110, 0x86, (s32)(s64)" Yes ", 0);
        item_act_h_draw_text_fmt_a(0x110, 0x94, (s32)(s64)"_444 No ", 0);
    } else {
        item_act_h_draw_text_fmt_a(0x110, 0x86, (s32)(s64)"_444 Yes ", 0);
        item_act_h_draw_text_fmt_a(0x110, 0x94, (s32)(s64)" No ", 0);
    }

    next_op = 0x64;
    if (((pad_buttons_held.raw & PAD_UP) != 0U) && ((pad_buttons_pressed & PAD_UP) != 0)) {
        mc_save_work.format_status = (mc_save_work.format_status == 0);
    }
    if (((pad_buttons_held.raw & PAD_DOWN) != 0U) && ((pad_buttons_pressed & PAD_DOWN) != 0)) {
        mc_save_work.format_status = (mc_save_work.format_status == 0);
    }
    if (((pad_buttons_held.raw & PAD_CROSS) != 0U) && ((pad_buttons_pressed & PAD_CROSS) != 0)) {
        mc_save_work.sync_done = 0;
        if (mc_save_work.format_status == 0) {
            next_op = 0xC8;
            mc_save_work.sub_step = 0;
        } else {
            next_op = 0x12C;
        }
        mc_save_work.mc_state = 0;
    }
    if (((pad_buttons_held.raw & PAD_CIRCLE) != 0U) && ((pad_buttons_pressed & PAD_CIRCLE) != 0)) {
        next_op = 0x12C;
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0;
    }

    return next_op;
}
