/* Ring cast spell C state dispatcher (0x001AC1A8 - 0x001AC1EC). */
#include "common.h"
#include "ring/ring_cast_i.h"

void ring_cast_i_spell_c_update(RingCastISpell *spell) {
    effect_w33_c_find_spell_target();
    ring_wave_spell_state_funcs[spell->state](spell);
}
