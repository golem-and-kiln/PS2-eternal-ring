/* Top and sub-category menu navigation handlers. */
#include "common.h"
#include "item/item_act_e.h"

void item_act_e_menu_top(void) {
    s8 unused_buf[0x50];
    s32 step;
    s32 choice;
    s32 slide;

    (void)unused_buf;
    step = ring_menu_work.step;
    if (ring_menu_work.equip_slots[0] == 0) {
        item_draw_menu_screen_frame();
        item_draw_status_summary_panel(0x1C, 0x10);
        sound_draw_clock_header(0x190, 0x14);
        sound_draw_element_stats(0x1A0, 0x6C, 0x90, 0);
        effect_update_config_menu(0, -1);
        choice = effect_update_config_menu(4, 0);
        switch (choice) {
            case 8:
                item_act_a_set_cursor_target(0x2C, ring_menu_work.page_index * 0x10 + 0x70, 0xC);
                break;
            case 0:
                ring_clear_menu_selection();
                ring_menu_work.state = 1;
                ring_menu_work.step = 0x10;
                break;
            default:
                if (choice & 0x100) {
                    ring_menu_work.sub_menu_a = choice & 0xFF;
                    ring_menu_work.equip_slots[0] = 1;
                    effect_emit_a_close_menu(0);
                    effect_emit_a_close_menu(4);
                }
                break;
        }
    } else {
        item_draw_menu_screen_frame();
        slide = 0x10 - step;
        item_draw_status_summary_panel(0x1C, slide * 0xC - 0xB0);
        sound_draw_clock_header(0x288 - (slide * 0xF8) / 16, 0x14);
        sound_draw_element_stats(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        ring_menu_work.step++;
        if (ring_menu_work.step >= 0x11) {
            ring_clear_menu_selection();
            switch (ring_menu_work.sub_menu_a) {
                case 0:
                    ring_menu_work.state = 0xC;
                    item_act_a_set_cursor_target(0x1A, 0x26, 0x10);
                    break;
                case 1:
                    ring_menu_work.state = 0xD;
                    item_act_a_set_cursor_target(0x1A, 0x2A, 0x10);
                    break;
                case 2:
                    ring_menu_work.state = 0xE;
                    item_act_a_set_cursor_target(-0x40, 0x2A, 0x10);
                    ring_menu_work.equip_slots[7] = pad_button_layout_type[0];
                    break;
            }
        }
    }
}

void item_act_e_menu_sub(void) {
    s8 unused_buf[0x50];
    s32 step;
    s32 choice;
    s32 slide;

    (void)unused_buf;
    step = ring_menu_work.step;
    if (ring_menu_work.equip_slots[0] == 0) {
        item_draw_menu_screen_frame();
        item_draw_status_summary_panel(0x1C, 0x10);
        sound_draw_clock_header(0x190, 0x14);
        sound_draw_element_stats(0x1A0, 0x6C, 0x90, 0);
        effect_update_config_menu(0, -1);
        choice = effect_update_config_menu(5, 0);
        switch (choice) {
            case 8:
                item_act_a_set_cursor_target(0x2C, ring_menu_work.page_index * 0x10 + 0x70, 0xC);
                break;
            case 0:
                ring_clear_menu_selection();
                ring_menu_work.state = 1;
                ring_menu_work.step = 0x10;
                break;
            default:
                if (choice & 0x100) {
                    ring_menu_work.sub_menu_b = choice & 0xFF;
                    ring_menu_work.equip_slots[0] = 1;
                    effect_emit_a_close_menu(0);
                    effect_emit_a_close_menu(5);
                }
                break;
        }
    } else {
        item_draw_menu_screen_frame();
        slide = 0x10 - step;
        item_draw_status_summary_panel(0x1C, slide * 0xC - 0xB0);
        sound_draw_clock_header(0x288 - (slide * 0xF8) / 16, 0x14);
        sound_draw_element_stats(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        ring_menu_work.step++;
        if (ring_menu_work.step >= 0x11) {
            ring_clear_menu_selection();
            switch (ring_menu_work.sub_menu_b) {
                case 0:
                    ring_menu_work.state = 8;
                    break;
                case 1:
                    ring_menu_work.state = 9;
                    break;
                case 2:
                    ring_menu_work.state = 0xA;
                    break;
                case 3:
                    ring_menu_work.state = 0xB;
                    break;
            }
        }
    }
}
