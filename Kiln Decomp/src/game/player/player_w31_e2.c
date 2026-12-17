/* Player homing spell initialization (0x00192D30 - 0x00192E13). */
#include "common.h"
#include "player/player_w31_e.h"

void player_w31_e_homing_spell_init(PlayerW31ESpell *spell) {
    PlayerW31ESpell *preset;

    sound_ops_a_play_se_3d(0x206, 0x3C006C, spell->pos, 2560.0f);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        preset->active = 0;
        spell->timer = 0x2D0;
        return;
    }
    effect_w45_a_offset_pos_by_rot(spell, 24.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 0;
    spell->radius = 1024.0f;
    spell->timer = 0x30C;
    spell->max_timer = 0x30C;
    spell->target = player_spell_find_nearest_homing_target(spell, 2);
}
