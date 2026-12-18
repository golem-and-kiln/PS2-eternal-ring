/* Ring bind spell state dispatcher. */
#include "common.h"
#include "ring/ring_act.h"

void ring_act_bind_update(RingActSpell *spell) {
    ring_bind_state_funcs[spell->state](spell);
}
