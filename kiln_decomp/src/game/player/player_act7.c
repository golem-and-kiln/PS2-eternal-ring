/* Player barrage spell state dispatch. */
#include "common.h"
#include "player/player_act.h"

extern void (*player_spell_barrage_funcs[])(SpellProjectile *spell);

void player_spell_barrage_update(SpellProjectile *spell) {
    player_spell_barrage_funcs[spell->state](spell);
}
