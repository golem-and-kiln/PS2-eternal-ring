/* Ring spell particle timer copy helper (0x001AF2E8 - 0x001AF31C). */
#include "common.h"
#include "ring/ring_w33_a.h"

void ring_w33_a_copy_particle_timer(RingW33ASpell *spell) {
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    spell->timer = spell->max_timer;
}
