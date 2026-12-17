/* Entity bone state range check (0x0012C2E8 - 0x0012C360). */
#include "common.h"
#include "entity/entity_w30_e.h"

s32 entity_w30_e_has_bone_state_in_range(EntityW30EActor *actor, u32 tag_kind, s32 min_state, s32 max_state) {
    u16 *entry = actor->meta->bone_tags;
    EntityW30EBone *bones = actor->bones;
    s32 remaining = 0x20;

    do {
        u16 tag = *entry;

        if ((tag >> 13) == tag_kind) {
            s32 bone_idx = tag & 0xFF;

            if (bone_idx < actor->bone_count) {
                u16 state_id = bones[bone_idx].state_id;

                if (state_id >= min_state && state_id <= max_state) {
                    return 1;
                }
            }
        }
        remaining--;
        entry++;
    } while (remaining > 0);
    return 0;
}
