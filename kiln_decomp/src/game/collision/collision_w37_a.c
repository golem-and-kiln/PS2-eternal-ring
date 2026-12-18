/* Winged/serpent collision-action helpers and wing bone motion (0x0013F068 - 0x0013F35F). */
#include "common.h"
#include "collision/collision_w37_a.h"

extern void collision_act_b_idle_nop(void *ctrl);
extern void collision_act_b_on_die(void *ctrl);
extern void collision_act_b_on_hit(void *ctrl);
extern void collision_w47_b_serpent_fall_step(void *ctrl, void *actor);

extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 channel_mask);
extern void entity_act_e_deactivate(void *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
// match: entity_ops.h omits f32 *pos and trailing f32 volume passed in $f12
extern u8 entity_alloc_voice(void *slot, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern void entity_free_voice(void *slot, s32 stop_flag);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
extern s32 entity_play_sfx_1c6(void *slot);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void collision_w37_a_fall_step(CollisionW37ACtrl *ctrl, CollisionW37AActor *actor) {
    f32 next_vel_y;

    if (ctrl->step_state == 0) {
        ctrl->track_flag = 0;
        ctrl->velocity[1] = 0.0f;
        ctrl->fall_accel = 0.5f;
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 5, 0, 0.4f);
    entity_act_h_ease_angle_toward(&actor->rot[0], -1.5707963f, 15.0f);
    next_vel_y = ctrl->velocity[1] + ctrl->fall_accel;
    ctrl->velocity[1] = next_vel_y;
    if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}

void collision_w37_a_wing_flap_update(CollisionW37ACtrl *ctrl, CollisionW37AActor *actor) {
    s32 step_a;
    s32 step_b;
    f32 angle_a;
    f32 angle_b;
    f32 ease_rate;
    CollisionW37AModel *model;

    ctrl->step_substate = 0;
    if (ctrl->track_flag != 0) {
        step_a = entity_rand_range(0x2A, 0x3C);
        ease_rate = 0.3f;
        step_b = entity_rand_range(0x2A, 0x3C);
        angle_a = entity_ping_pong_deg(&ctrl->wing_angle_a, &ctrl->wing_dir_a, step_a, -0xA, 0x32);
        angle_b = entity_ping_pong_deg(&ctrl->wing_angle_b, &ctrl->wing_dir_b, step_b, -0xA, 0x32);
        model = actor->model;
        model->bones[2].rot[1] = angle_a;
        model->bones[35].rot[1] = -angle_a;
        model->bones[3].rot[1] = angle_b;
        model->bones[4].rot[1] = -angle_b;
        collision_w37_a_ease_wing_rot(actor, 2, ease_rate);
        collision_w37_a_ease_wing_rot(actor, 4, ease_rate);
        collision_w37_a_ease_wing_rot(actor, 3, ease_rate);
        collision_w37_a_ease_wing_rot(actor, 0x23, ease_rate);
        collision_w37_a_alloc_voice(ctrl);
    } else {
        collision_w37_a_stop_voice(ctrl, 0);
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
}

void collision_w37_a_free_voice(CollisionW37ACtrl *ctrl) {
    collision_w37_a_stop_voice(ctrl, 1);
}

void collision_w37_a_alloc_voice(CollisionW37ACtrl *ctrl) {
    entity_alloc_voice(ctrl, 2, 0x7F, ctrl->actor->pos, 1600.0f);
}

void collision_w37_a_stop_voice(CollisionW37ACtrl *ctrl, s32 stop_flag) {
    entity_free_voice(ctrl, stop_flag);
}

void collision_w37_a_ease_wing_rot(CollisionW37AActor *actor, s32 bone_idx, f32 rate) {
    CollisionW37AKeyframe *keyframe;
    CollisionW37ABone *bone;
    f32 rot_x;
    f32 rot_z;

    keyframe = actor->anim_bank->tracks[0]->keyframes;
    bone = &actor->model->bones[bone_idx];
    rot_x = bone->rot[0];
    rot_z = bone->rot[2];
    bone->rot[0] = rot_x + ((keyframe->rot[0] - rot_x) * rate);
    bone->rot[2] = rot_z + ((keyframe->rot[2] - rot_z) * rate);
}

void collision_w37_a_set_wings_active(CollisionW37ACtrl *ctrl, s32 active) {
    u8 flag;

    ctrl->track_flag = active;
    flag = active != 0;
    ctrl->actor->model->bones[2].skip_anim = flag;
    ctrl->actor->model->bones[4].skip_anim = flag;
    ctrl->actor->model->bones[3].skip_anim = flag;
    ctrl->actor->model->bones[35].skip_anim = flag;
}

void collision_w37_a_init_serpent(CollisionW37ACtrl *ctrl) {
    ctrl->flags_5a |= 2;
    ctrl->track_flag = 0;
    ctrl->on_damage = collision_act_b_on_die;
    ctrl->on_die = collision_act_b_on_die;
    ctrl->on_hit = collision_act_b_on_hit;
    ctrl->on_step = collision_w47_b_serpent_fall_step;
    entity_w31_d_queue_step_handler(ctrl, collision_act_b_idle_nop);
}
