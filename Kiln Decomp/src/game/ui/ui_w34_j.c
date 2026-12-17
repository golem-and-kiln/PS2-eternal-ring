/* Spell A particle initializer (0x001B7D58 - 0x001B7D6F). */
#include "common.h"
#include "ui/ui_w34_j.h"

void ui_w34_j_spell_a_init(UiW34JSpell *spell) {
    spell->timer = 1;
    spell->max_timer = 0x20;
    spell->active_flag = 0;
}
