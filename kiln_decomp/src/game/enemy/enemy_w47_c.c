/* Enemy debug menu SFX parameter editor (0x00158280 - 0x001583EF). */
#include "common.h"
#include "enemy/enemy_w47_c.h"

void enemy_w47_c_debug_menu_edit_sfx(EnemyW47CDebugMenu *panel, EnemyW47CCtrl *ctrl) {
    s32 selected;
    s32 sub_selected;

    selected = panel->selected;
    sub_selected = panel->sub_selected;
    if (panel->initialized == 0) {
        selected = 0;
        panel->initialized = 1;
        sub_selected = 0;
    }
    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x200, 0x100, &selected, 1, 0, 0xA, 1);
    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &sub_selected, 1, 0, 1, 0);
    panel->selected = selected;
    panel->sub_selected = sub_selected;
    if (sub_selected == 0) {
        entity_w46_h_step_u8_range(pad_debug_buttons_held, 0x20, 0x80, &ctrl->sfx_params[selected][0], 1, 0, 0x7F, 0);
    } else {
        entity_w46_h_step_u8_range(pad_debug_buttons_held, 0x20, 0x80, &ctrl->sfx_params[selected][1], 1, 1, 0x7F, 0);
    }
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x2000) {
        entity_play_sfx_channel_default(ctrl, selected);
    }
    if ((*(volatile s32 *)&pad_debug_buttons_held & *(volatile s32 *)&pad_debug_buttons_pressed) & 0x4000) {
        entity_free_voice(ctrl, 0);
        enemy_debug_menu_set_state(panel, enemy_debug_menu_main);
    }
}
