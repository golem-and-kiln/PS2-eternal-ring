/* Player homing spell state dispatch. */
#include "common.h"
#include "player/player_act.h"

extern void (*player_homing_burst_state_funcs[])(SpellProjectile *spell);

void player_spell_homing_update(SpellProjectile *spell) {
    player_homing_burst_state_funcs[spell->state](spell);
}
