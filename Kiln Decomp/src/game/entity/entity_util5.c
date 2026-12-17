/* Entity clamped degree bone aiming wrapper (0x0012DF30 - 0x0012DF90). */
#include "common.h"
#include "entity/entity_util.h"

extern void entity_aim_bone_clamped_rad(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, void *limits, f32 rate);

void entity_aim_bone_clamped_deg(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *limits_deg, f32 rate) {
    f32 limits_rad[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        limits_rad[i] = (limits_deg[i] * PI) / 180.0f;
    }
    entity_aim_bone_clamped_rad(actor, bone_idx, parent_idx, target_pos, limits_rad, rate);
}
