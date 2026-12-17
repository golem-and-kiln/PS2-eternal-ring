/* Map zone C guardian attack B, update, head aiming, and hit handler (0x00150D40 - 0x001511FF). */
#include "common.h"
#include "map/map_zone_c.h"
#include "math/vu0.h"
#include <libvu0.h>

extern s32 effect_sfx_and_step_motion(MapZoneCCtrl *ctrl, s32 anim_base, s32 part_mask);
extern s32 entity_act_c_blend_or_play(MapZoneCCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern void entity_act_c_step_ctrl_masked(MapZoneCCtrl *ctrl, s32 channel_mask);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
// match: entity_util.h declares s16 wait_limit, but retail caller passes s32 without narrowing
extern void entity_set_step_state(MapZoneCCtrl *ctrl, void *handler, s32 wait_limit);
extern void entity_w31_a_update_actor_matrices(MapZoneCActor *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, MapZoneCBone *bone);
extern void entity_matrix_to_euler_yzx(f32 *out_euler, sceVu0FMATRIX mat);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern void entity_aim_bone_at_target_y_offset(MapZoneCActor *actor, s32 bone_a, s32 bone_b, f32 *offset, f32 y_offset);
extern s32 entity_w31_d_queue_step_handler(MapZoneCCtrl *ctrl, void *handler);
extern s32 map_zone_c_guardian_strafe_and_aim(MapZoneCCtrl *ctrl, s32 flag);
extern s32 map_w47_a_is_target_in_aim_cone(MapZoneCCtrl *ctrl);
// match: caller passes s32 param_b without u16 narrowing matching retail callsite
extern void map_w35_i_fire_beam(MapZoneCCtrl *ctrl, s32 param_a, s32 param_b, s32 param_c);

void map_zone_c_guardian_attack_b(MapZoneCCtrl *ctrl, MapZoneCActor *actor) {
    s32 target_band;
    f32 blend_speed;

    target_band = map_zone_c_guardian_strafe_and_aim(ctrl, ctrl->step_state != 0);
    switch (ctrl->step_state) {
    case 0:
        ctrl->active_flag = 1;
        ctrl->action_timer = 0;
        /* fallthrough */
    case 1:
        blend_speed = 0.1f;
        entity_act_c_blend_or_play(ctrl, 3, 0xA, ctrl->step_timer, 0x28, blend_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x1E, blend_speed, 0) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (actor->bones[19].frame_timer == 0x14) {
            entity_play_sfx_channel_default(ctrl, 3);
        }
        if (map_w47_a_is_target_in_aim_cone(ctrl) != 0) {
            ctrl->action_timer++;
        } else {
            ctrl->action_timer = 0;
        }
        if (target_band < 3) {
            if (((f32)ctrl->step_timer >= map_zone_c_guardian_attack_timeout) || (ctrl->action_timer >= (s32)map_zone_c_guardian_aim_lock_ticks)) {
                map_w35_i_fire_beam(ctrl, 0xB, 0x98, 1);
                entity_set_step_state(ctrl, map_zone_c_guardian_idle, entity_rand_range(0x28, 0x50));
            }
        }
        break;
    }
}

void map_zone_c_guardian_update(MapZoneCCtrl *ctrl, MapZoneCActor *actor) {
    MapZoneCActor *linked_actor;
    MapZoneCBone *bones;

    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 4);
    if (ctrl->active_flag != 0) {
        MapZoneCVec4 offset = map_zone_c_guardian_aim_offset_vec4;
        entity_aim_bone_at_target_y_offset(actor, 5, 4, offset.vec, 0.0f);
    } else {
        entity_act_c_step_ctrl_masked(ctrl, 8);
        ctrl->aim_pitch = 0.0f;
    }
    entity_act_h_ease_angle_toward(actor->bones[3].rot, ctrl->aim_pitch, map_zone_c_guardian_pitch_ease_rate);
    map_zone_c_guardian_aim_head(actor, ctrl->move_speed);
    if (actor->active_mask & 4) {
        bones = actor->bones;
        if ((bones[8].anim_id == 0) && (bones[8].frame_timer == 0x15)) {
            entity_play_sfx_channel_default(ctrl, 2);
        }
    }
    linked_actor = ctrl->actor;
    if (linked_actor->cull_dist == 0.0f) {
        linked_actor->cull_dist = 500.0f;
    }
    if (ctrl->attack_cooldown != 0) {
        ctrl->attack_cooldown--;
    }
    ctrl->mode_timer++;
    ctrl->mode++;
}

void map_zone_c_guardian_aim_head(MapZoneCActor *actor, f32 pitch_rad) {
    sceVu0FMATRIX basis_mat;
    sceVu0FMATRIX bone_mat;
    sceVu0FMATRIX rot_mat;
    sceVu0FVECTOR dir;
    sceVu0FVECTOR euler;
    s32 i;

    entity_w31_a_update_actor_matrices(actor);
    dir[0] = actor->world_mat[2][0];
    dir[2] = actor->world_mat[2][2];
    dir[1] = 0.0f;
    dir[3] = 0.0f;
    Vector_Normalize(basis_mat[2], dir);
    basis_mat[1][0] = 0.0f;
    basis_mat[1][1] = 1.0f;
    basis_mat[1][2] = 0.0f;
    basis_mat[1][3] = 0.0f;
    Vector_Cross(basis_mat[0], basis_mat[1], basis_mat[2]);
    sceVu0RotMatrixX(rot_mat, identity_matrix, pitch_rad);
    Matrix_Multiply(basis_mat, basis_mat, rot_mat);
    entity_act_h_transpose_matrix(bone_mat, &actor->bones[4]);
    Matrix_Multiply(basis_mat, bone_mat, basis_mat);
    entity_matrix_to_euler_yzx(euler, basis_mat);
    for (i = 0; i < 4; i++) {
        entity_act_h_ease_angle_toward(&actor->bones[7].rot[i], euler[i], 1.0f);
        entity_act_h_ease_angle_toward(&actor->bones[11].rot[i], euler[i], 1.0f);
    }
}

void map_zone_c_guardian_on_hit(MapZoneCCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->active_flag = 0;
    }
    ctrl->vel[1] += 0.1f;
    if (effect_sfx_and_step_motion(ctrl, 3, 0xB) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_zone_c_guardian_idle);
    }
}
