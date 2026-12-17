/* Player burst spell initializer (0x001901A0 - 0x001901EB). */
#include "common.h"
#include "player/player_w50_h.h"

void player_w50_h_burst_spell_init(PlayerW50HSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xA;
    spell->active_flag = 1;
}
