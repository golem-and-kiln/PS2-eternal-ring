/* Memory card centered prompt box drawing helpers. */
#include <stdint.h>
#include "common.h"
#include "save/save_ops.h"

extern void item_w44_h_draw_panel_default(s32 x, s32 y, s32 width, s32 style, s32 alpha);
extern void ui_draw_prompt_box(s32 x, s32 y, s32 color, s32 width, s32 style, s32 alpha);
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_draw_font_text_blend(s32 x, s32 y, s8 *text);

void McSave_DrawPromptBox(const s8 *text, s32 text_y, s32 char_count) {
    s32 box_x = (0x1E - char_count) * 8;

    item_w44_h_draw_panel_default(box_x, text_y, (char_count + 1) * 0x14 + 0xA, 0, 0xFF);
#ifdef __mips__
    /* match: 3-arg call leaves $a3 untouched */
    ((void (*)(s32, s32, const s8 *))item_act_h_draw_text_fmt_a)(box_x + 0xE, text_y + 0xA, text);
#else
    item_act_h_draw_text_fmt_a(box_x + 0xE, text_y + 0xA, (s32)(uintptr_t)text, 0);
#endif
}

void McSave_DrawColoredPromptBox(const s8 *text, s32 text_y, s32 char_count) {
    s32 box_x = (0x1E - char_count) * 8;

    ui_draw_prompt_box(box_x, text_y, 0xFFFFFA, (char_count + 1) * 0x14 + 0xA, 0, 0xFF);
    item_draw_font_text_blend(box_x + 0xE, text_y + 0xA, (s8 *)text);
}
