/* Ring cast K bolt update dispatcher (0x00199718). */
#include "common.h"
#include "ring/ring_cast_k.h"

void ring_cast_k_update_bolt(RingCastKSpell *spell) {
    effect_w33_c_find_spell_target();
    ring_cast_bolt_state_funcs[spell->state](spell);
}
