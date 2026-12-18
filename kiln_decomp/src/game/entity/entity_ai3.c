/* Entity sentinel hit/death callbacks, aiming helpers, and caster init/idle. */
#include "common.h"
#include "entity/entity_ai.h"
#include "math/vu0.h"

extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 param1, s32 param2, s32 param3);
extern s32 entity_act_c_blend_channels(EntityAiCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_free_voice(EntityAiCtrl *ctrl, s32 stop_flag);
extern void entity_calc_pitch_yaw_angles(f32 *out_angles, f32 *from_pos, f32 *to_pos);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(EntityAiCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern s32 entity_w41_b_has_entity_id(EntityAiCtrl *ctrl, s32 entity_id);
extern f32 entity_act_d_sin_quarter_turn(s32 timer, s32 duration);
extern void entity_act_e_deactivate(EntityAiCtrl *ctrl);
extern void enemy_w48_f_caster_decide(EntityAiCtrl *ctrl, EntityAiActor *actor);

s32 entity_sentinel_check_owner_hit(EntityAiCtrl *ctrl, EntityAiHitInfo *hit) {
    EntityAiCtrl *cur;

    if (entity_w41_b_has_entity_id(ctrl->parent, 0x2E) == 0) {
        return 1;
    }
    if (hit->owner == ctrl->parent) {
        return 2;
    }
    cur = ctrl->parent->child;
    while (cur != NULL) {
        if (entity_w41_b_has_entity_id(cur, 0x30) != 0 && hit->owner == cur) {
            return 2;
        }
        cur = cur->sibling;
    }
    return 1;
}

void entity_sentinel_on_hit(EntityAiCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->wait_limit = 0x1E;
        ctrl->step_state++;
    }
    ctrl->velocity[1] += 0.5f;
    if (ctrl->step_timer > ctrl->wait_limit) {
        entity_w31_d_queue_step_handler(ctrl, entity_sentinel_idle_or_attack);
    }
}

void entity_sentinel_on_die(EntityAiCtrl *ctrl, EntityAiActor *actor) {
    f32 progress;
    f32 scale;

    if (ctrl->step_state == 0) {
        entity_free_voice(ctrl, 0);
        ctrl->step_state++;
    }
    progress = entity_act_d_sin_quarter_turn(ctrl->step_timer, 0x78);
    scale = 1.0f - progress;
    actor->scale[2] = scale;
    actor->scale[1] = scale;
    actor->scale[0] = scale;
    if (0.99f <= progress) {
        entity_act_e_deactivate(ctrl);
    }
}

void entity_ai_set_sub_action(EntityAiCtrl *ctrl, EntityAiSubActionFn action_fn) {
    ctrl->sub_action = action_fn;
    ctrl->phase_timer = 0;
    ctrl->action_timer = 0;
}

void entity_sentinel_advance_offset(EntityAiCtrl *ctrl) {
    s32 idx;

    idx = (ctrl->track_target + 1) & 3;
    ctrl->track_target = idx;
    ctrl->offset_x = entity_sentinel_patrol_offsets[idx].x;
    ctrl->offset_y = entity_sentinel_patrol_offsets[idx].y;
}

void entity_ai_aim_at_target(EntityAiCtrl *ctrl, EntityAiActor *actor, f32 turn_rate) {
    f32 mat[4][4];
    f32 offset[4];
    f32 world_pos[4];
    f32 angles[4];
    f32 yaw;

    entity_build_xz_basis(mat, ctrl->target_pos, actor->pos);
    offset[0] = ctrl->offset_x;
    offset[1] = ctrl->offset_y;
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    Vector_ApplyMatrix(world_pos, mat, offset);
    Vector_Add(world_pos, ctrl->target_pos, world_pos);
    entity_calc_pitch_yaw_angles(angles, actor->pos, world_pos);
    entity_act_h_ease_angle_toward(&actor->rot[0], -angles[0], turn_rate);
    yaw = angles[1] + TWO_PI;
    yaw -= (f32)(s32)(yaw / TWO_PI) * TWO_PI;
    entity_act_h_ease_angle_toward(&actor->rot[1], yaw - PI, turn_rate);
}

void entity_caster_init(EntityAiCtrl *ctrl) {
    ctrl->phase = 0;
    ctrl->track_target = 0;
    ctrl->linked_entity = NULL;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 2, 8, 2);
    ctrl->on_update = entity_caster_update;
    ctrl->on_hit_b = ctrl->on_hit_a = entity_caster_on_hit;
    ctrl->on_damage = (EntityAiDamageFn)entity_caster_on_die;
    ctrl->ai_kind = 0x31;
    entity_w31_d_queue_step_handler(ctrl, entity_caster_idle);
}

void entity_caster_idle(EntityAiCtrl *ctrl) {
    ctrl->track_target = 0;
    entity_act_c_blend_channels(ctrl, 3, 0, ctrl->step_timer, 0x14, 1, 0.2f);
    if (entity_w41_b_set_band_step_handler(ctrl, enemy_w48_f_caster_decide, enemy_w48_f_caster_decide,
                      enemy_w48_f_caster_decide, enemy_w48_f_caster_decide, NULL) != 0) {
        ctrl->track_target = 1;
    }
}
