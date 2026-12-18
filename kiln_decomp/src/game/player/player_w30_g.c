/* Player spell state dispatcher (0x001901F0 - 0x00190233). */
#include "common.h"
#include "player/player_w30_g.h"

void player_w30_g_spell_update(PlayerW30GSpell *spell) {
    effect_w33_c_find_spell_target();
    player_spell_proj_state_funcs[spell->state](spell);
}
