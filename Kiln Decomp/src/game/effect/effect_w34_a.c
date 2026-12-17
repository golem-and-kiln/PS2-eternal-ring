/* Projectile spell initialization and state dispatcher (0x00189198 - 0x001891FF). */
#include "common.h"
#include "effect/effect_w34_a.h"

void effect_w34_a_spell_init(EffectW34ASpell *spell) {
    spell->move_speed = 25.0f;
    spell->scale = 1.0f;
    spell->timer = 0x12C;
    spell->param_34 = 0;
    spell->active_flag = 1;
}

void effect_w34_a_spell_update(EffectW34ASpell *spell) {
    effect_arc_spell_state_funcs[spell->state](spell);
}
