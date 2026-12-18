/* Spell vertical drop state setter C (0x001866C8 - 0x001866F7). */
#include "common.h"
#include "effect/effect_w45_a.h"

void effect_w45_a_drop_spell_c(EffectW45ASpell *spell) {
    spell->timer = 0x28;
    spell->move_speed = 1.0f;
    spell->active_flag = 0;
    spell->pos[1] -= 5.0f;
}
