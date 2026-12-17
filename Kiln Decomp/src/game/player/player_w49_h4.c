/* Player spell G initialization (0x00196498 - 0x00196533). */
#include "common.h"
#include "player/player_w49_h.h"

void player_w49_h_spell_g_init(PlayerW49HSpell *spell) {
    f32 dist;
    ActiveActorSlot *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
        (target_actor = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target_actor = target_actor, ring_cast_c_snap_target_to_ground(spell, dist) != 0)) {
        spell->timer = 0x40;
        spell->state = 4;
        return;
    }
    spell->active_slot = NULL;
    spell->state = 0;
    spell->dir_mode = 0;
    spell->radius = spell->pos[1];
    spell->timer = 0xB4;
    effect_w29_b_set_active_actor_marks(0x194);
}
