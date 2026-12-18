/* Ring cast A ground height probe and target timeout check helpers (0x001A91A8 - 0x001A9244). */
#include "common.h"
#include "ring/ring_cast_a.h"

s32 ring_cast_a_probe_max_height(RingCastASpell *spell, f32 *out_max) {
    f32 pair[2];

    if (spell->target_actor == NULL || effect_w29_b_get_target_bounds(spell, &pair[0], &pair[1], 0.05f) != 0) {
        return -1;
    }
    *out_max = (pair[1] < pair[0]) ? pair[0] : pair[1];
    return 0;
}

s32 ring_cast_a_check_target_timeout(RingCastASpell *spell) {
    ActiveActorSlot *target_slot;
    RingCastATargetActor *actor;

    target_slot = spell->target_actor;
    if (target_slot == NULL) {
        return 0;
    }
    actor = (RingCastATargetActor *)target_slot->actor;
    return (player_light_dark_stats[1] - actor->stats->timer_val) >= 0x32;
}
