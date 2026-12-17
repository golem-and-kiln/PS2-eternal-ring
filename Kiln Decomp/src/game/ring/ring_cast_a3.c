/* Ring cast A target center snap helper (0x001AA4D8). */
#include "common.h"
#include "ring/ring_cast_a.h"

s32 ring_cast_a_snap_to_target_center(RingCastASpell *spell) {
    ActiveActorSlot *target_slot;

    target_slot = spell->target_actor;
    if (target_slot == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target_slot->actor->position);
    spell->pos[1] -= ((RingCastATargetActor *)target_slot->actor)->height * 0.5f;
    return 0;
}
