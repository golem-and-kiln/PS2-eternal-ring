/* Ring cast K wave update dispatcher and start state handler (0x0019A470 - 0x0019A4BC). */
#include "common.h"
#include "ring/ring_cast_k.h"

void ring_cast_k_update_wave(RingCastKSpell *spell) {
    ring_cast_k_wave_state_funcs[spell->state](spell);
}

void ring_cast_k_wave_start(RingCastKSpell *spell) {
    spell->state = 1;
    spell->timer = 0x12D;
}
