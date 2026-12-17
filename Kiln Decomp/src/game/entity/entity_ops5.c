/* Entity conditional apply helper. */
#include "entity/entity_ops.h"

s32 entity_try_apply(EntitySlot *slot, s32 mode) {
    if (core_check_actor_bone_group_player_hit(slot, mode) != 0) {
        entity_apply_actor_spell_damage(slot, mode);
        return 1;
    }
    return 0;
}
