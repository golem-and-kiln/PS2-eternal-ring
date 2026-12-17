/* Ring missile spell state dispatcher. */
#include "common.h"
#include "ring/ring_spell.h"

void ring_spell_missile_update(RingSpell *spell) {
    effect_w33_c_find_spell_target();
    ring_missile_state_funcs[spell->state](spell);
}
