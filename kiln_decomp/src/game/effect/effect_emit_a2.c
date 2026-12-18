/* Menu close helper (0x0016B6C8 - 0x0016B6EB). */
#include "common.h"
#include "effect/effect_emit_a.h"

void effect_emit_a_close_menu(s32 menu_id) {
    effect_config_menus[menu_id].timer = 0;
    effect_config_menus[menu_id].state = 0;
}
