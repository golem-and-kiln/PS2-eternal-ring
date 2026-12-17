/* Spell effect W33E state dispatch and initial state handler (0x00186DD8 - 0x00186E23). */
#include "common.h"
#include "effect/effect_w33_e.h"

void effect_w33_e_update(EffectW33ESpell *spell) {
    effect_twin_flare_spell_funcs[spell->state](spell);
}

void effect_w33_e_state_0(EffectW33ESpell *spell) {
    spell->state = 1;
    spell->timer = 0x12D;
}
