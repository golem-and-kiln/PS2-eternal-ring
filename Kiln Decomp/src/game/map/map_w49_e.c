/* Map guardian spell cast action (0x0014B688 - 0x0014B7BC). */
#include "common.h"
#include "map/map_w49_e.h"

extern s32 entity_act_c_blend_channels(MapW49ECtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_act_c_is_anim_finished(MapW49EActor *actor, s32 channel, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_w31_d_turn_toward_target(MapW49ECtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapW49ECtrl *ctrl, void *handler);
extern void *entity_w44_e_spawn_aimed_bone_spell(MapW49ECtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
extern void map_guardian_action_idle(MapW49ECtrl *ctrl);

void map_w49_e_guardian_cast(MapW49ECtrl *ctrl, MapW49EActor *actor) {
    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    switch (ctrl->step_state) {
    case 0:
        ctrl->start_yaw = 0.0f;
        ctrl->step_state += 1;
        break;
    case 1:
        if (entity_act_c_blend_channels(ctrl, 3, 0xB, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
            if (entity_w44_e_spawn_aimed_bone_spell(ctrl, 0xA2, 3, 0x12) == NULL) {
                ctrl->track_target += 1;
                ctrl->cast_cooldown = entity_rand_range(1, 0xA);
            } else {
                ctrl->track_target = 0;
                ctrl->cast_cooldown = entity_rand_range(0x96, 0xF0);
            }
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (entity_act_c_is_anim_finished(actor, 0, 0xB) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
        }
        break;
    }
}
