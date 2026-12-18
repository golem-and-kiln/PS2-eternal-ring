/* Ring spell noop and flag reset stubs (part 1: 0x001B86A8 - 0x001B86B8). */
#include "common.h"
#include "ui/ui_menu.h"

void ui_menu_effect_noop_a(void) {
}

void ui_menu_effect_clear_active_flag(UiMenuSpell *spell) {
    spell->active_flag = 0;
}

void ui_menu_effect_noop_b(void) {
}
