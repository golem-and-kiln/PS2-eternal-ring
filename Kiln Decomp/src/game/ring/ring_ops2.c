/* Ring menu button prompt layout switch. */
#include "ring/ring_ops.h"

void ring_draw_menu_prompts(void) {
    s16 menu_mode;

    menu_mode = ring_menu_buffer->menu_mode;
    switch (ring_menu_work.state) {
        case 1:
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 9, 0xD0, 0xCA);
            item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            break;
        case 2:
            break;
        case 3:
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
            item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            break;
        case 4:
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
            item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            break;
        case 5:
            item_act_a_draw_item_icon(0, 9, 0xD0, 0xCA);
            break;
        case 6:
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
            item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            break;
        case 7:
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
            item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            break;
        case 8:
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(1, 7, 0x80, 0xCA);
                item_act_a_draw_item_icon(7, 6, 0xD0, 0xCA);
            }
            item_act_a_draw_item_icon(0, 9, 0x158, 0xCA);
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(5, 2, 0x1C0, 0xCA);
            }
            break;
        case 9:
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(2, 5, 0x80, 0xCA);
            }
            item_act_a_draw_item_icon(0, 9, 0xD8, 0xCA);
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(5, 2, 0x140, 0xCA);
            }
            break;
        case 10:
            item_act_a_draw_item_icon(0, 9, 0xD0, 0xCA);
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            }
            break;
        case 11:
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(2, 5, 0x80, 0xCA);
            }
            item_act_a_draw_item_icon(0, 9, 0xD8, 0xCA);
            if (menu_mode != 0) {
                item_act_a_draw_item_icon(5, 2, 0x140, 0xCA);
            }
            break;
        case 12:
            if (ring_menu_equip_slots[0] == 3 || ring_menu_equip_slots[0] == 5) {
                item_act_a_draw_item_icon(5, 2, 0x80, 0xCA);
                item_act_a_draw_item_icon(4, 4, 0xE8, 0xCA);
                item_act_a_draw_item_icon(0, 9, 0x168, 0xCA);
            } else {
                item_act_a_draw_item_icon(5, 2, 0x80, 0xCA);
                item_act_a_draw_item_icon(1, 8, 0xE8, 0xCA);
                item_act_a_draw_item_icon(0, 9, 0x15C, 0xCA);
            }
            break;
        case 13:
            if (ring_menu_equip_slots[0] == 0) {
                item_act_a_draw_item_icon(5, 2, 0x80, 0xCA);
                item_act_a_draw_item_icon(1, 8, 0xE8, 0xCA);
                item_act_a_draw_item_icon(0, 9, 0x15C, 0xCA);
            } else {
                item_act_a_draw_item_icon(5, 2, 0x80, 0xCA);
                item_act_a_draw_item_icon(4, 4, 0xE8, 0xCA);
                item_act_a_draw_item_icon(0, 9, 0x168, 0xCA);
            }
            break;
        case 14:
            item_act_a_draw_item_icon(4, 8, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 9, 0xE8, 0xCA);
            break;
        case 15:
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
            item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
            item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
            break;
    }
}
