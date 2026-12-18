/* Model combat arena boundary push helper. */
#include "common.h"
#include "model/model_ops.h"

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);

// match: caller declares s32 effect_id to match callsite argument promotion
extern void entity_w31_a_spawn_bone_spell_simple(s32 effect_id, ModelActor *actor, s32 bone_idx, f32 *offset);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);

void model_combat_arena_push(ModelCtrl *ctrl, s32 bone_idx, f32 *offset) {
    s32 inside = (Vec_DistanceXZ(arena_center_pos, ctrl->actor->pos) <= 1750.0f);

    if (inside != 0) {
        entity_w31_a_spawn_bone_spell_simple(0x17, ctrl->actor, bone_idx, offset);
        entity_play_sfx_channel_default(ctrl, 7);
    } else {
        entity_play_sfx_channel_default(ctrl, 6);
    }
}
