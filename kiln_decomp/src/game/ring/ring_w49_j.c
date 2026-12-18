/* Ring spell bound-target initializer (0x001AC938 - 0x001AC988). */
#include "common.h"
#include "ring/ring_w49_j.h"

void ring_w49_j_init_bound_spell(RingW49JSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0xA;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->phase_timer = 0;
    spell->active_flag = 1;
}
