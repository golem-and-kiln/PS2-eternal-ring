/* Memory card format confirmation, card formatting progress, and card-switched prompt UI. */
#include "common.h"
#include "ui/ui_mc_save_format.h"

s32 mc_save_step_confirm_format(void) {
    s32 pulse;
    s32 next_op;

    pulse = mc_save_work.frame_counter % 0x40;
    if (pulse >= 0x21) {
        pulse = 0x40 - pulse;
    }
    next_op = 0x12C;

    item_w44_h_draw_footer_icons(0);
    item_w44_h_draw_panel_default(0x18, 0x64, 0x208, 0x24, 0xFF);
    item_act_h_draw_text_fmt_a(0x38, 0x69, (s32)(s64)"MEMORY CARD(PS2) must be formatted to save.", 0);
    item_act_h_draw_text_fmt_a(0x78, 0x75, (s32)(s64)"Check MEMORY CARD(PS2) again?", 0);
    effect_draw_solid_rect(0xF0, (mc_save_work.format_status * 0xE) + 0x86, 0x98, 0xC, 0x202080, pulse * 4);

    if (mc_save_work.format_status == 0) {
        item_act_h_draw_text_fmt_a(0x110, 0x86, (s32)(s64)" Yes ", 0);
        item_act_h_draw_text_fmt_a(0x110, 0x94, (s32)(s64)"_444 No ", 0);
    } else {
        item_act_h_draw_text_fmt_a(0x110, 0x86, (s32)(s64)"_444 Yes ", 0);
        item_act_h_draw_text_fmt_a(0x110, 0x94, (s32)(s64)" No ", 0);
    }

    if (((pad_buttons_held.raw & PAD_UP) != 0U) && ((pad_buttons_pressed & PAD_UP) != 0)) {
        mc_save_work.format_status = (mc_save_work.format_status == 0);
    }
    if (((pad_buttons_held.raw & PAD_DOWN) != 0U) && ((pad_buttons_pressed & PAD_DOWN) != 0)) {
        mc_save_work.format_status = (mc_save_work.format_status == 0);
    }
    if (((pad_buttons_held.raw & PAD_CROSS) != 0U) && ((pad_buttons_pressed & PAD_CROSS) != 0)) {
        mc_save_work.sync_done = 0;
        if (mc_save_work.format_status == 0) {
            mc_save_work.info_checked = 0;
            next_op = 0;
        } else {
            next_op = -1;
        }
        mc_save_work.mc_state = 0;
    }
    if (((pad_buttons_held.raw & PAD_CIRCLE) != 0U) && ((pad_buttons_pressed & PAD_CIRCLE) != 0)) {
        next_op = -1;
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0;
    }

    return next_op;
}

s32 mc_save_step_format_card(void) {
    s32 next_op = 0xC8;

    if (mc_save_work.sub_step == 0) {
        s32 poll_result;

        mc_save_work.pad_0C = 0;
        poll_result = ui_mc_save_poll_card_info();
        if (poll_result == 0) {
            mc_save_work.sub_step = 1;
            return 0xC8;
        }
        if (poll_result == -1) {
            return 0xC8;
        }
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0;
        return poll_result;
    }

    if ((mc_save_work.mc_state == 0) && (McSave_FormatCard() == 0)) {
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0x10;
        mc_save_work.info_checked = 0;
    }

    item_w44_h_draw_panel_default(0x40, 0x64, 0x1CC, 0xC, 0xFF);
    item_act_h_draw_text_fmt_a(0xE0, 0x6E, (s32)(s64)"Formatting...", 0);
    item_act_h_draw_text_fmt_a(0x60, 0x7A, (s32)(s64)"Please do not remove MEMORY CARD(PS2).", 0);

    if ((mc_save_work.mc_state == 0x10) && (mc_save_work.sync_done != 0)) {
        if (mc_save_work.sync_result == 0) {
            mc_save_work.mc_state = 0;
            mc_save_work.info_checked = 1;
            next_op = 0;
            mc_save_work.sync_done = 0;
        } else if (mc_save_work.sync_result < 0) {
            next_op = 0xBB8;
        }
    }

    return next_op;
}

s32 mc_save_step_confirm_cancel(void) {
    s32 next_op = 0;

    item_w44_h_draw_footer_icons(1);
    if ((mc_save_work.pending_op == 4) && (mc_save_work.info_checked != 0)) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(0x38, 0x64, 0x1CC, 0xC, 0xFF);
            item_act_h_draw_text_fmt_a(0x9C, 0x6E, (s32)(s64)"MEMORY CARD(PS2) switched.", 0);
            item_act_h_draw_text_fmt_a(0xE2, 0x7A, (s32)(s64)"Load failed.", 0);
        } else {
            item_w44_h_draw_panel_default(0x28, 0x64, 0x1F4, 0xC, 0xFF);
            item_act_h_draw_text_fmt_a(0x98, 0x6E, (s32)(s64)"MEMORY CARD(PS2) switched.", 0);
            item_act_h_draw_text_fmt_a(0x78, 0x7A, (s32)(s64)"Validity of data not guaranteed.", 0);
        }
        if (((pad_buttons_held.raw & PAD_CIRCLE) != 0U) && ((pad_buttons_pressed & PAD_CIRCLE) != 0)) {
            next_op = -2;
        }
    } else {
        item_w44_h_draw_panel_default(0x40, 0x64, 0x1CC, 0xC, 0xFF);
        item_act_h_draw_text_fmt_a(0xA4, 0x6E, (s32)(s64)"MEMORY CARD(PS2) switched.", 0);
        item_act_h_draw_text_fmt_a(0xF4, 0x7A, (s32)(s64)"Check again.", 0);
        if (((pad_buttons_held.raw & PAD_CIRCLE) != 0U) && ((pad_buttons_pressed & PAD_CIRCLE) != 0)) {
            next_op = -1;
        }
    }

    return next_op;
}
