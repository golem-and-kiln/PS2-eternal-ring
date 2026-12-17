/* Item menu icon flag setters and footer icon rendering helper. */
#include "common.h"
#include "item/item_w44_h.h"

void item_w44_h_clear_icon_flag(void) {
    item_menu_icon_enabled = 0;
}

void item_w44_h_set_icon_flag(void) {
    item_menu_icon_enabled = 1;
}

void item_w44_h_draw_footer_icons(s32 mode) {
    switch (mode) {
    case 0:
        item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
        item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        break;
    case 1:
        item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
        break;
    }
}
