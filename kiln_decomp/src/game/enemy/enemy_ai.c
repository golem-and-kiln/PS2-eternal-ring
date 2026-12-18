/* Enemy debug menu flags and motion parameter editors. */
#include "common.h"
#include "enemy/enemy_ai.h"

extern void entity_debug_tune_s16(EnemyDebugEditField *entries, s32 count, s32 *selected, s32 wrap);
extern void enemy_debug_menu_main(EnemyDebugMenu *menu);

void enemy_debug_menu_edit_flags(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugFlags *flags) {
    u32 index;

    (void)ctrl;

    for (index = 0; index < 8U; index++) {
        enemy_debug_flag_edit_fields[index].value = &flags->flags[index];
    }
    entity_debug_tune_s16(enemy_debug_flag_edit_fields, 7, enemy_debug_int4_fmt, 1);
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_main);
    }
}

void enemy_debug_menu_edit_params(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugParamTable *params) {
    s32 selected;
    u32 index;
    EnemyDebugParamGroup *group;

    (void)ctrl;

    if (panel->base.initialized == 0) {
        panel->base.selected = 0;
        panel->base.initialized = 1;
    }
    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x200, 0x100, &panel->base.selected, 1, 0, 7, 1);
    selected = panel->base.selected;
    group = &params->groups[selected];
    for (index = 0; index < 8U; index++) {
        enemy_debug_element_param_fields[index].value = &group->values_a[index];
    }
    for (index = 0; index < 8U; index++) {
        enemy_debug_element_param_fields[7 + index * 2].value = &group->pairs[index].low;
        enemy_debug_element_param_fields[8 + index * 2].value = &group->pairs[index].high;
    }
    entity_debug_tune_s16(enemy_debug_element_param_fields, 0x13, enemy_debug_int4_fmt, 0);
    panel->base.selected = selected;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_main);
    }
}
