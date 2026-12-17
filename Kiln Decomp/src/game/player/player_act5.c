/* Player storm spell initialization and state dispatch. */
#include "common.h"
#include "player/player_act.h"

extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern SpellProjectile *menu_spell_find_matching_slot(SpellProjectile *spell);
extern void effect_w29_b_set_active_actor_marks(s32 sfx_id);
// match: caller passes unused f32 dist arg matching retail callsite
extern s32 player_w33_d_snap_target_to_floor(SpellProjectile *spell, f32 dist);

extern void (*player_spell_storm_state_funcs[])(SpellProjectile *spell);

void player_spell_storm_init(SpellProjectile *spell) {
    f32 dist;
    ActiveActorSlot *actor_slot;

    if (menu_spell_find_matching_slot(spell) != NULL ||
        (actor_slot = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target.actor_slot = actor_slot, player_w33_d_snap_target_to_floor(spell, dist) != 0)) {
        spell->timer = 0x30;
        spell->state = 3;
        return;
    }
    spell->effect = NULL;
    spell->state = 0;
    spell->timer = 0xB4;
    effect_w29_b_set_active_actor_marks(0x244);
}

void player_spell_storm_update(SpellProjectile *spell) {
    player_spell_storm_state_funcs[spell->state](spell);
}
