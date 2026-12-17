/* Spell emitter B initializer (0x00183150 - 0x0018316B). */
#include "common.h"
#include "effect/effect_emit_d.h"

void effect_emit_d_spell_b_init(EffectEmitDSpell *spell) {
    spell->max_timer = effect_particle_params.life;
    spell->timer = 5;
    spell->active_flag = 0;
}
