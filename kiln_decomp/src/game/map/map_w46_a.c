/* Enemy strafe orbit movement step (0x00147F78 - 0x0014820B). */
#include "common.h"
#include "map/map_w46_a.h"
#include "math/vu0.h"
#include <libvu0.h>

extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_clamp_vector_length(f32 *vec, f32 max_len);
extern f32 entity_ctrl_dist_xz_to_target(MapW46ACtrl *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW46ACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_scale_velocity_and_move(MapW46ACtrl *ctrl, f32 scale);

f32 map_w46_a_strafe_orbit_step(MapW46ACtrl *ctrl, f32 max_dist) {
    sceVu0FMATRIX rot_mat;
    f32 local_vec[4];
    f32 world_vec[4];
    MapW46AActor *actor;
    f32 angle;
    f32 yaw;
    f32 dist;
    u16 bone_state;

    actor = ctrl->actor;
    angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
    yaw = ((angle - ((s32)(angle / TWO_PI) * TWO_PI)) - PI) - (ctrl->hover_vel_y * HALF_PI);
    while (yaw > PI) {
        yaw -= TWO_PI;
    }
    while (yaw < -PI) {
        yaw += TWO_PI;
    }

    dist = entity_ctrl_dist_xz_to_target(ctrl);
    ctrl->move_timer += 1;
    switch (ctrl->move_mode) {
    case 0:
        entity_act_h_ease_angle_toward(&actor->rot[1], yaw, 10.0f);
        if (entity_motion_op_b890(ctrl, ctrl->phase_a, ctrl->move_timer, 8, 1, 0.3f) != 0) {
            ctrl->move_mode += 1;
        }
        entity_w31_d_scale_velocity_and_move(ctrl, enemy_action_vel_decay);
        break;
    case 1:
        bone_state = actor->model->bones[0].state_id;
        if ((bone_state == 0xC) || (bone_state == 0x1D)) {
            entity_act_h_ease_angle_toward(&actor->rot[1], yaw, 10.0f);
            sceVu0RotMatrixY(rot_mat, identity_matrix, yaw);
            local_vec[0] = 0.0f;
            local_vec[1] = 0.0f;
            local_vec[2] = map_strafe_orbit_thrust;
            local_vec[3] = 0.0f;
            local_vec[0] = ((dist > max_dist) ? ctrl->hover_vel_y : -ctrl->hover_vel_y) * map_strafe_orbit_thrust;
            Vector_ApplyMatrix(world_vec, rot_mat, local_vec);
            Vector_Subtract(ctrl->velocity, ctrl->velocity, world_vec);
            entity_clamp_vector_length(ctrl->velocity, map_enemy_strafe_max_speed);
        } else {
            entity_act_h_ease_angle_toward(&actor->rot[1], yaw, 15.0f);
            ctrl->velocity[0] *= map_enemy_xz_vel_decay;
            ctrl->velocity[2] *= map_enemy_xz_vel_decay;
        }
        actor->pos[0] += ctrl->velocity[0];
        actor->pos[2] += ctrl->velocity[2];
        break;
    }
    return dist;
}
