/* Spell update state dispatch helper (0x00189948 - 0x0018998B). */
#include "common.h"
#include "effect/effect_w36_c.h"

void effect_w36_c_spell_update(EffectW36CSpell *spell) {
    effect_w33_c_find_spell_target(spell);
    effect_w36_c_spell_state_funcs[spell->state](spell);
}
