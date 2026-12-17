/* Spell 7 initialization (0x00180200 - 0x00180227). */
#include "common.h"
#include "effect/effect_w33_b.h"

void effect_w33_b_spell_7_init(EffectW33BSpell *spell) {
    spell->move_speed = 1.0f;
    spell->timer = 0x64;
    spell->phase_timer = 0;
    spell->active_flag = 0;
    effect_w29_b_set_spell_faction(spell, 0);
}
