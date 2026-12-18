/* Ring cast K target-snare update dispatcher (0x00199E08). */
#include "common.h"
#include "ring/ring_cast_k.h"

void ring_cast_k_update_snare(RingCastKSpell *spell) {
    ring_snare_helix_spell_funcs[spell->state](spell);
}
