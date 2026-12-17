/* Entity motion, part flag, and direct SFX helpers. */
#include "entity/entity_ops.h"

extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 flags);
extern s32 entity_act_c_seek_anim(EntitySlot *slot, s32 channel, s32 anim_id, u32 blend, s32 loop);
extern s32 entity_act_c_try_play_anim(EntitySlot *slot, s32 channel, s32 anim_id, s32 blend); /* match: wrapper omits unused $f12 speed parameter passed implicitly by caller */
// match: wrapper omits unused $f12 speed parameter passed implicitly by caller
extern s32 entity_act_c_blend_or_play(EntitySlot *slot, s32 channel, u8 anim_id, s32 timer, s16 blend, s32 flags);
// match: wrapper omits unused $f12 speed parameter passed implicitly by caller
extern s32 entity_act_c_step_blend_and_play(EntitySlot *slot, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_act_c_blend_pose(EntitySlot *slot, s32 channel, u8 anim_id); /* match: wrapper omits unused $f12 speed parameter passed implicitly by caller */
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

s32 entity_motion_op_b540(EntitySlot *slot, s32 anim_id, s32 flags) {
    return entity_play_actor_anim(slot, 0, anim_id, flags);
}

s32 entity_motion_op_b5f8(EntitySlot *slot, s32 anim_id, s32 blend, s32 loop) {
    return entity_act_c_seek_anim(slot, 0, anim_id, blend, loop);
}

s32 entity_motion_slot_b5f8(EntitySlot *slot, s32 idx, s32 blend) {
    return entity_act_c_seek_anim(slot, idx, slot->motion_ids[idx], blend, slot->motion_mask & (1 << idx));
}

s32 entity_motion_primary_b5f8(EntitySlot *slot, s32 blend) {
    return entity_act_c_seek_anim(slot, 0, slot->motion_ids[0], blend, slot->motion_mask & 1);
}

s32 entity_motion_op_b6b0(EntitySlot *slot, s32 anim_id, s32 blend) {
    return entity_act_c_try_play_anim(slot, 0, anim_id, blend);
}

s32 entity_motion_op_b890(EntitySlot *slot, s32 anim_id, s32 timer, s16 blend, s32 flags) {
    return entity_act_c_blend_or_play(slot, 0, anim_id, timer, blend, flags);
}

s32 entity_motion_op_b930(EntitySlot *slot, s32 anim_id, s32 timer, s16 blend, s32 flags) {
    return entity_act_c_step_blend_and_play(slot, 0, anim_id, timer, blend, flags);
}

s32 entity_motion_op_ba30(EntitySlot *slot, s32 anim_id) {
    return entity_act_c_is_anim_finished(slot, 0, anim_id);
}

s32 entity_motion_op_bae0(EntitySlot *slot, s32 anim_id) {
    return entity_act_c_blend_pose(slot, 0, (u8)anim_id);
}

void entity_set_part_flag(EntitySlot *slot, s32 index, s8 flag) {
    slot->parts[index].part_flag = flag;
}

s32 entity_play_sfx(EntitySlot *slot, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume) {
    return sound_ops_a_play_se_3d(sfx_id, (param_hi << 0x10) | param_lo, slot->actor->position, volume);
}
