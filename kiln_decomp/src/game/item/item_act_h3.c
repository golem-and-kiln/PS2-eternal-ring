/* Formatted text drawing wrappers. */
#include "common.h"
#include "item/item_act_h.h"
#include <stdio.h>

void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf((char *)item_format_text_buf, (const char *)item_banner_prefix_fmt, val_a, val_b);
    item_draw_font_text_blend(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf((char *)item_format_text_buf, (const char *)item_text_prefix_fmt, val_a, val_b);
    item_draw_font_text_blend(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf((char *)item_format_text_buf, (const char *)item_text_color_fmt, val_b, val_a);
    item_draw_font_text_blend(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_d(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf((char *)item_format_text_buf, (const char *)str_fmt_color_tag_text, val_b, val_a);
    item_draw_font_text_blend(pos_x, pos_y, item_format_text_buf);
}
