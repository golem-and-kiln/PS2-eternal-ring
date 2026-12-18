/* Spell burst emitter initializer (0x00183930 - 0x00183947). */
#include "common.h"
#include "effect/effect_emit_d.h"

void effect_emit_d_burst_init(EffectEmitDSpell *spell) {
    spell->timer = 0x3C;
    spell->active_flag = 0;
    effect_w29_b_set_spell_faction(spell, 0);
}
