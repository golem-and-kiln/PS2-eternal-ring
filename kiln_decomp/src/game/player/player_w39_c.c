/* Player spell initialization helper (0x00199D48 - 0x00199E03). */
#include "common.h"
#include "player/player_w39_c.h"

void player_w39_c_spell_init(PlayerW39CSpell *spell) {
    f32 dist;
    PlayerW39CActorSlot *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
        (target_actor = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target = target_actor,
         ((s32 (*)(PlayerW39CSpell *, f32))(void *)ring_cast_b_sync_target_pos)(spell, dist) != 0)) {
        spell->timer = 0x40;
        spell->state = 3;
        return;
    }
    spell->state = 0;
    spell->timer = 0xB4;
    effect_w29_b_set_active_actor_marks(0x10E);
}
