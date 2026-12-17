/* Spell C particle initializer (0x001B8258 - 0x001B829F). */
#include "common.h"
#include "ui/ui_w34_j.h"

void ui_w34_j_spell_c_init(UiW34JSpell *spell) {
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    spell->timer = 0x20;
    spell->pos[1] -= spell->height_offset;
}
