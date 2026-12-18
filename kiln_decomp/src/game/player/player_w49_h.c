/* Player spell A initialization (0x00194928 - 0x00194973). */
#include "common.h"
#include "player/player_w49_h.h"

void player_w49_h_spell_a_init(PlayerW49HSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0x3C;
    spell->active_flag = 1;
}
