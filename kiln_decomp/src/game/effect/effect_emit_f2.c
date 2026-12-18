/* Orb B emitter initializer (0x001817F8 - 0x00181837). */
#include "common.h"
#include "effect/effect_emit_f.h"

void effect_emit_f_orb_b_init(EffectEmitFSpell *spell) {
    effect_w29_b_set_spell_faction(spell, 0);
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    spell->timer = 1;
}
