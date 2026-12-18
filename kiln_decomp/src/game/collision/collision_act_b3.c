/* Serpent boss collision-action behaviors (part 3: 0x0013F580 - 0x0013FCF7). */
#include "common.h"
#include "collision/collision_act_b.h"
#include <math.h>

extern f64 fabs(f64 value);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_ApplyMatrix(f32 *dst, f32 matrix[4][4], f32 *src);
extern void Vector_Copy(f32 *dst, f32 *src);

extern void entity_aim_bone_euler(CollisionActBActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *cfg);
extern void entity_calc_pitch_yaw_angles(f32 *out_angles, f32 *from_pos, f32 *to_pos);
extern s32 effect_sfx_motion_primary(void *ctrl, s32 anim_base);

extern void entity_act_c_step_ctrl_masked(CollisionActBCtrl *ctrl, s32 slot);
extern s32 entity_play_actor_anim(CollisionActBActor *actor, s32 param_a, s32 param_b, s32 param_c);
extern s32 entity_act_c_blend_or_play(CollisionActBCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void *entity_spawn_actor_spell(CollisionActBCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern f32 entity_w31_a_calc_bone_aim_yaw_wrapped(CollisionActBActor *actor, s32 bone_idx, f32 *target_pos);
extern void entity_aim_bone_at_target_y_offset(CollisionActBActor *actor, s32 bone_a, s32 bone_b, f32 *offset, f32 y_offset);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 entity_id);
extern void entity_act_e_init_targets(void *ctrl);
extern void collision_act_c_calc_head_target(f32 *out_pos, CollisionActBCtrl *ctrl, CollisionActBActor *actor);
extern void collision_serpent_solve_neck_ik(CollisionActBActor *actor, f32 *pos);
extern void collision_boss_sync_part_status(CollisionActBCtrl *ctrl_a, CollisionActBCtrl *ctrl_b);

void collision_act_b_boss_idle(CollisionActBCtrl *ctrl, CollisionActBActor *actor) {
    f32 target_pos[4];
    f32 angle;
    f32 wrapped_yaw;

    if (ctrl->step_state == 0) {
        ctrl->idle_timer = 0;
        ctrl->step_state += 1;
    }
    entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0x1E, 0.1f, 0);
    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x3C, 0.05f, 1);
    collision_act_c_calc_head_target(target_pos, ctrl, actor);
    collision_serpent_solve_neck_ik(actor, target_pos);
    entity_aim_bone_at_target_y_offset(actor, 0x17, 0x16, serpent_neck_upper_aim_limits, 0.0f);
    entity_aim_bone_at_target_y_offset(actor, 0x18, 0x17, serpent_boss_head_aim_limits_b, 0.0f);
    if (Vec_DistanceXZ(actor->model->bones[24].mat[3], ctrl->target_pos) <= boss_idle_attack_range) {
        angle = entity_w31_a_calc_bone_aim_yaw_wrapped(actor, 0x17, ctrl->target_pos) + TWO_PI;
        ctrl->idle_timer += 1;
        wrapped_yaw = (angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI;
        if ((ctrl->idle_timer >= 0xB5) || (fabs((f64)wrapped_yaw) <= (f64)DEG_TO_RAD(3.0f))) {
            entity_w31_d_queue_step_handler(ctrl, collision_act_b_boss_attack);
        }
    } else {
        ctrl->idle_timer = 0;
    }
}

void collision_act_b_boss_attack(CollisionActBCtrl *ctrl, CollisionActBActor *actor) {
    f32 world_pos[4];
    f32 offset_vec[4];
    f32 aim_pos[4];
    f32 src_pos[4];
    f32 angles[4];
    s32 update_target;
    f32 angle;

    update_target = 1;
    switch (ctrl->step_state) {
    case 0:
        ctrl->aim_y_offset = 0.0f;
        ctrl->aim_z_offset = -serpent_attack_init_aim_offset;
        entity_play_actor_anim(actor, 1, 2, 0);
        ctrl->step_state += 1;
        /* fall through */
    case 1:
        ctrl->aim_z_offset *= serpent_boss_aim_z_decay;
        if (Vec_DistanceXZ(ctrl->target_pos, actor->model->bones[17].mat[3]) < serpent_boss_close_range) {
            ctrl->aim_z_offset = -serpent_head_close_y_offset;
        }
        entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x14, 0.1f, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x1E, 0.05f, 0) != 0) {
            update_target = 0;
        }
        if (ctrl->step_timer >= 0x3D) {
            f32 aim_y;

            aim_y = ctrl->aim_pos[1] + 50.0f;
            ctrl->aim_z_offset = 0.0f;
            ctrl->aim_y_offset = serpent_boss_attack_aim_y_offset;
            src_pos[0] = ctrl->aim_pos[0];
            src_pos[1] = aim_y;
            src_pos[2] = ctrl->aim_pos[2];
            src_pos[3] = 0.0f;
            entity_calc_pitch_yaw_angles(angles, actor->model->bones[24].mat[3], src_pos);
            angle = angles[1] + TWO_PI;
            angles[1] = (angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI;
            entity_spawn_actor_spell(ctrl, 0x88, 0, actor->model->bones[24].mat[3], angles);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        ctrl->aim_y_offset *= boss_attack_aim_y_decay;
        if (entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 0xA, 0.4f, 0) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        } else {
            update_target = 0;
        }
        break;
    case 3:
        ctrl->aim_y_offset *= boss_attack_aim_y_decay;
        ctrl->step_timer += 1;
        if (ctrl->step_timer >= 0x3D) {
            entity_w31_d_queue_step_handler(ctrl, collision_act_b_boss_idle);
        }
        break;
    }

    if (update_target != 0) {
        ctrl->aim_pos[0] = ctrl->target_pos[0];
        ctrl->aim_pos[1] = ctrl->target_pos[1];
        ctrl->aim_pos[2] = ctrl->target_pos[2];
    }
    aim_pos[0] = ctrl->aim_pos[0];
    aim_pos[1] = ctrl->aim_pos[1];
    aim_pos[2] = ctrl->aim_pos[2];
    aim_pos[3] = 0.0f;
    entity_aim_bone_euler(actor, 0x17, 0x16, aim_pos, serpent_neck_upper_aim_limits);
    offset_vec[0] = 0.0f;
    offset_vec[1] = ctrl->aim_z_offset;
    offset_vec[2] = -ctrl->aim_y_offset;
    offset_vec[3] = 0.0f;
    Vector_ApplyMatrix(world_pos, actor->model->bones[23].mat, offset_vec);
    Vector_Add(world_pos, world_pos, actor->model->bones[23].mat[3]);
    collision_serpent_solve_neck_ik(actor, world_pos);
    entity_aim_bone_euler(actor, 0x18, 0x17, aim_pos, serpent_boss_head_aim_limits_b);
}

void collision_act_b_boss_release(CollisionActBCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    collision_boss_sync_part_status(ctrl, ctrl->child);
}

void collision_act_b_boss_sync_parts(CollisionActBCtrl *ctrl, u16 flags) {
    CollisionActBCtrl *other;
    s32 other_type;

    if (ctrl->slot_type == 0x13) {
        other = ctrl->child;
        other_type = 0x20;
    } else if (ctrl->slot_type == 0x20) {
        other = ctrl->parent;
        other_type = 0x13;
    } else {
        return;
    }

    if (entity_w41_b_has_entity_id(other, other_type) == 0) {
        return;
    }
    if (flags & 0x10) {
        entity_act_e_init_targets(other);
    }
    collision_act_b_sync_part_hp(other, ctrl, 2);
    collision_act_b_sync_part_hp(other, ctrl, 4);
    collision_act_b_sync_part_hp(other, ctrl, 5);
    collision_act_b_sync_part_hp(other, ctrl, 6);
    collision_act_b_sync_part_hp(other, ctrl, 7);
    collision_boss_sync_part_status(ctrl, other);
}

void collision_act_b_sync_part_hp(CollisionActBCtrl *dst, CollisionActBCtrl *src, s32 idx) {
    if (dst->part_vals[idx] < src->part_vals[idx]) {
        dst->part_vals[idx] = src->part_vals[idx];
    } else {
        src->part_vals[idx] = dst->part_vals[idx];
    }
}

void collision_act_b_boss_on_die(CollisionActBCtrl *ctrl, CollisionActBActor *actor) {
    f32 bone_pos[4];
    f32 aim_pos[4];

    if (ctrl->step_state == 0) {
        ctrl->velocity[1] = -boss_die_init_vel_y;
    }
    entity_act_c_blend_or_play(ctrl, 1, 3, ctrl->step_timer, 4, 0.4f, 0);
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, collision_act_b_boss_idle);
    }
    Vector_Copy(bone_pos, actor->model->bones[23].mat[3]);
    bone_pos[1] += ctrl->velocity[1];
    ctrl->velocity[1] *= boss_death_head_vel_decay;
    collision_serpent_solve_neck_ik(actor, bone_pos);
    aim_pos[0] = ctrl->target_pos[0];
    aim_pos[1] = bone_pos[1] - 100.0f;
    aim_pos[2] = ctrl->target_pos[2];
    aim_pos[3] = 0.0f;
    entity_aim_bone_euler(actor, 0x17, 0x16, aim_pos, serpent_neck_upper_aim_limits);
}
