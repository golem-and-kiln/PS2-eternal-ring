/* Player target spell initialization (0x00194440 - 0x001944E7). */
#include "common.h"
#include "player/player_w38_f.h"

void player_w38_f_target_spell_init(PlayerW38FSpell *spell) {
    f32 dist;
    PlayerW38FActorSlot *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
        (target_actor = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target = target_actor, player_w33_d_snap_to_target_center(spell) != 0)) {
        spell->timer = 0x40;
        spell->state = 1;
        return;
    }
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 1;
    spell->timer = 0x186;
    effect_w29_b_max_actor_mark(target_actor, 0x186);
}
