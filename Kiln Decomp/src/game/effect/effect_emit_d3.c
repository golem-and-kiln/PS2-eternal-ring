/* Spell emitter C initializer (0x001833D0 - 0x001833EB). */
#include "common.h"
#include "effect/effect_emit_d.h"

void effect_emit_d_spell_c_init(EffectEmitDSpell *spell) {
    spell->max_timer = effect_particle_params.life;
    spell->timer = 0x14;
    spell->active_flag = 0;
}
