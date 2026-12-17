/* Player screen flash spell initialization (0x001929F0 - 0x00192AAB). */
#include "common.h"
#include "player/player_w31_e.h"

void player_w31_e_screen_flash_init(PlayerW31ESpell *spell) {
    PlayerW31ESpell *preset;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x214, 0x440050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        player_render_work.screen_fx_timer = 0x1A4;
        spell->timer = 2;
        preset->active = 0;
        return;
    }
    player_render_work.screen_fx_timer = 0x1E0;
    spell->timer = 2;
    spell->active_flag = 0;
}
