/* Memory card save/load error prompt dialogs. */
#include "common.h"
#include "core/game.h"
#include "save/save_ops.h"

extern void item_w44_h_draw_footer_icons(s32 mode);

s32 McSave_ShowFormatFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox(str_mc_format_failed, 0x64, 0xD);
    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}

s32 McSave_ShowLoadFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox(str_load_data_failed, 0x64, 0xF);
    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}

s32 McSave_ShowNoSavedData(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox(mc_no_saved_data_str, 0x64, 0xF);
    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}

s32 McSave_ShowInsertCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox(str_insert_memory_card, 0x64, 0x13);
    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}

s32 McSave_ShowNoCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox(str_no_memory_card_detected, 0x64, 0x14);
    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}
