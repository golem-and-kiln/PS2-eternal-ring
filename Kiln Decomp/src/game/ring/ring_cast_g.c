/* Ring cast spell A init and state dispatcher (0x001AD8F0 - 0x001AD97C). */
#include "common.h"
#include "ring/ring_cast_g.h"

void ring_cast_g_spell_a_init(RingCastGSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 10;
    spell->max_timer = 10;
    spell->radius = 48.0f;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 0;
}

void ring_cast_g_spell_a_update(RingCastGSpell *spell) {
    ring_shard_burst_state_funcs[spell->state](spell);
}
