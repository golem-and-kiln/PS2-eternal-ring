/* Ring beam spell initialization and state dispatcher. */
#include "common.h"
#include "ring/ring_spell.h"
#include <stdint.h>

void ring_spell_beam_init(RingSpell *spell) {
    RingSpellVec4 unused_vec;
    RingSpellVec4 color;
    RingSpellTargetSlot *effect_slot;

    spell->state = 0;
    spell->phase_timer = 0;
    unused_vec = effect_scale_three_quarter_vec4;
    color = effect_color_128_vec4;
    spell->timer = 0x3C;
    ring_w50_g_update_orbit_pos(spell, 0x3C);
    effect_particle_params.tag.words.low = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.high = 0;
    ((volatile RingParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
    effect_slot = effect_spawn_particle(0x8A, 0xA, spell->pos, spell->rot, unused_vec.vec, color.vec);
    tex_ops_a_select_anim_slot((s32)(uintptr_t)effect_slot->actor, 0);
    effect_w29_b_set_spell_faction(spell, 0);
}

void ring_spell_beam_update(RingSpell *spell) {
    ring_spell_beam_state_funcs[spell->state](spell);
}
