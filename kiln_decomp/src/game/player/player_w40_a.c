/* Player healing spell initialization helper (0x001918B8 - 0x00191907). */
#include "common.h"
#include "player/player_w40_a.h"

void player_w40_a_spell_init(PlayerW40ASpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->param_1C = 0;
    spell->timer = 0xA;
    spell->active_flag = 1;
}
