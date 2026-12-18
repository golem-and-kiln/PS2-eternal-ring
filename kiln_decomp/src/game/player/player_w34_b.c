/* Player spell state initialization and update dispatcher (0x00190688 - 0x0019071F). */
#include "common.h"
#include "player/player_w34_b.h"

void player_w34_b_spell_init(PlayerW34BSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0xA;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0xA;
    spell->active_flag = 0;
}

void player_w34_b_spell_update(PlayerW34BSpell *spell) {
    effect_w33_c_find_spell_target(spell);
    player_ground_stream_state_funcs[spell->state](spell);
}
