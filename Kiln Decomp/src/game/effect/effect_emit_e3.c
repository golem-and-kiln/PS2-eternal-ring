/* Beam emitter initializer (0x0018AFD8 - 0x0018B00F). */
#include "common.h"
#include "effect/effect_emit_e.h"

void effect_emit_e_beam_init(EffectEmitESpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->active_flag = 0;
    spell->timer = 0xA;
}
