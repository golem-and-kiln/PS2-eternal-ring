/* Spell emitter A initializer (0x00182ED8 - 0x00182EFF). */
#include "common.h"
#include "effect/effect_emit_d.h"

void effect_emit_d_spell_a_init(EffectEmitDSpell *spell) {
    spell->max_timer = effect_particle_params.life;
    spell->sub_timer = effect_particle_params.fade;
    spell->timer = 5;
    spell->active_flag = 0;
}
