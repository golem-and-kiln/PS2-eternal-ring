/* Primary map object aim and action state helpers (0x0014C748 - 0x0014C820). */
#include "map_object/mapobj_ops.h"

extern s32 entity_act_c_blend_or_play(MapObjCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void entity_w31_a_update_actor_matrices(MapObjActor *actor);
extern void entity_aim_bone_clamped_rad(MapObjActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);

s32 mapobj_toggle_attack_anim(s32 anim_id) {
    return (anim_id != 9) ? 9 : 8;
}

s32 mapobj_blend_idle_anim(MapObjCtrl *ctrl, s32 timer) {
    return entity_act_c_blend_or_play(ctrl, 0, 0, timer, 0x28, 0.08f, 1);
}

void mapobj_aim_upper_bones(MapObjCtrl *ctrl, MapObjActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_rad(actor, 3, 2, ctrl->target_pos, mapobj_upper_bone_a_aim_limits_rad, mapobj_upper_bone_a_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_rad(actor, 5, 4, ctrl->target_pos, mapobj_upper_bone_aim_limits, mapobj_upper_bone_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
}

void mapobj_set_action(MapObjCtrl *ctrl, MapObjActionFn action_fn) {
    ctrl->action_fn = action_fn;
    ctrl->action_timer = 0;
    ctrl->track_target = 0;
}

void mapobj_set_action_if_changed(MapObjCtrl *ctrl, MapObjActionFn action_fn) {
    if (ctrl->action_fn != action_fn) {
        mapobj_set_action(ctrl, action_fn);
    }
}
