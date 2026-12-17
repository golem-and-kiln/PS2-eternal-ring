/* Ring emitter effect initializer and state dispatcher (0x0018E180 - 0x0018E1FB). */
#include "common.h"
#include "effect/effect_emit_b.h"

void effect_emit_b_ring_init(EffectEmitBSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 192.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xA;
    spell->active_flag = 0;
}

void effect_emit_b_ring_update(EffectEmitBSpell *spell) {
    effect_delayed_chain_state_funcs[spell->state](spell);
}
