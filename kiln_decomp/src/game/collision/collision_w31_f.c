/* Collision entity part mask and animation channel helpers (0x0013D440 - 0x0013D4CC). */
#include "common.h"
#include "collision/collision_w31_f.h"

extern void entity_set_part_flag(CollisionW31FActor *actor, s32 index, s8 flag);
extern void entity_act_c_set_bone_channel_mask_range(CollisionW31FActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_act_c_is_anim_finished(CollisionW31FActor *actor, s32 channel, s32 anim_id);

void collision_w31_f_init_parts(CollisionW31FCtrl *ctrl) {
    entity_set_part_flag(ctrl->actor, 2, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x25, 0x2A, 2);
}

void collision_w31_f_set_track_flag(CollisionW31FCtrl *ctrl, s32 track_flag) {
    ctrl->track_flag = track_flag;
}

void collision_w31_f_set_sub_mode(CollisionW31FCtrl *ctrl, s32 sub_mode) {
    ctrl->sub_mode = sub_mode;
    ctrl->motion_timer_b = ctrl->motion_timer_a = 0;
}

u8 collision_w31_f_get_anim_channel(CollisionW31FCtrl *ctrl) {
    return ctrl->actor->anim_channel;
}

s32 collision_w31_f_is_channel_anim_finished(CollisionW31FCtrl *ctrl) {
    CollisionW31FActor *actor = ctrl->actor;

    return entity_act_c_is_anim_finished(actor, 1, actor->anim_channel);
}
