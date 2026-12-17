/* Spell B particle initializer (0x001B8020 - 0x001B802F). */
#include "common.h"
#include "ui/ui_w34_j.h"

void ui_w34_j_spell_b_init(UiW34JSpell *spell) {
    spell->active_flag = 0;
    spell->timer = 1;
}
