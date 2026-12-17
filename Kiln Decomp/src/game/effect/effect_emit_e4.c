/* Target-orb emitter initializer and state dispatcher (0x0018B198 - 0x0018B1E3). */
#include "common.h"
#include "effect/effect_emit_e.h"

void effect_emit_e_target_orb_init(EffectEmitESpell *spell) {
    spell->active_flag = 0;
    spell->state = 0;
    spell->timer = 1;
}

void effect_emit_e_target_orb_update(EffectEmitESpell *spell) {
    effect_target_orb_pillar_funcs[spell->state](spell);
}
