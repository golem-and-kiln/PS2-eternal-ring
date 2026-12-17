/* Ring cast spell B state dispatcher (0x001ABB70 - 0x001ABBB4). */
#include "common.h"
#include "ring/ring_cast_i.h"

void ring_cast_i_spell_b_update(RingCastISpell *spell) {
    effect_w33_c_find_spell_target();
    ring_pillar_wave_spell_funcs[spell->state](spell);
}
