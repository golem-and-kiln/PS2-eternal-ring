/* Aerial flyer hit/die handlers, state queries, anim playback, and goal helpers (0x0014F160 - 0x0014F550). */
#include "common.h"
#include <math.h>
#include "map_object/mapobj_behav.h"
#include "effect/effect_ops.h"
#include "math/vu0.h"
#include <libvu0.h>

extern s32 entity_act_c_blend_or_play(MapObjBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void entity_w31_a_update_actor_matrices(MapObjBehavActor *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, MapObjBehavBone *bone);
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat); // match: retail entity_matrix_to_euler_yzx takes 2 args
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, MapObjBehavCtrl *ctrl, f32 *pos); // match: out is f32 *vec
extern s32 entity_w31_d_queue_step_handler(MapObjBehavCtrl *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(MapObjBehavCtrl *ctrl);
extern void entity_act_e_deactivate(MapObjBehavCtrl *ctrl);
// match: callback signature in mapobj_behav3.c
extern void map_w30_c_flyer_idle_setup(void);
extern void map_w41_h_flyer_takeoff(void *ctrl, void *actor);
extern void map_w41_h_flyer_hover(void *ctrl);

void mapobj_flyer_on_hit(MapObjBehavCtrl *ctrl) {
    ctrl->velocity[1] += mapobj_flyer_vel_y_step;
    if (ctrl->step_state == 0) {
        ctrl->move_active = 0;
    }
    ctrl->velocity[1] += 0.1f;
    if (effect_sfx_and_step_motion((EffectController *)ctrl, 3, 1) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
    }
}

void mapobj_flyer_on_die(MapObjBehavCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->step_state += 1;
    }
    if (ctrl->step_timer >= 0x3D) {
        entity_act_e_deactivate(ctrl);
    }
}

s32 mapobj_flyer_is_idle_state(MapObjBehavCtrl *ctrl) {
    return entity_w31_d_get_step_handler(ctrl) == map_w30_c_flyer_idle_setup;
}

s32 mapobj_flyer_get_alert_level(MapObjBehavCtrl *ctrl) {
    void *handler = entity_w31_d_get_step_handler(ctrl);

    if ((handler == map_w41_h_flyer_takeoff) || (handler == ctrl->on_damage) || (handler == mapobj_flyer_on_die)) {
        return 2;
    }
    return 1;
}

s32 mapobj_flyer_play_anim_a(MapObjBehavCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed) {
    if (ctrl->aim_active != anim_id) {
        ctrl->aim_active = anim_id;
        ctrl->motion_timer_a = 0;
    }
    return entity_act_c_blend_or_play(ctrl, 0, (u8)anim_id, ctrl->motion_timer_a, (s16)blend, speed, flags);
}

s32 mapobj_flyer_play_anim_b(MapObjBehavCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed) {
    if (ctrl->track_active != anim_id) {
        ctrl->track_active = anim_id;
        ctrl->motion_timer_b = 0;
    }
    return entity_act_c_blend_or_play(ctrl, 1, (u8)anim_id, ctrl->motion_timer_b, (s16)blend, speed, flags);
}

void mapobj_flyer_tilt_wings(MapObjBehavActor *actor, f32 pitch_angle) {
    sceVu0FMATRIX basis;
    sceVu0FMATRIX bone_mat;
    sceVu0FMATRIX rot_mat;
    f32 fwd_vec[4];
    f32 euler[4];
    s32 i;

    entity_w31_a_update_actor_matrices(actor);
    fwd_vec[0] = actor->forward[0];
    fwd_vec[2] = actor->forward[2];
    fwd_vec[1] = 0.0f;
    fwd_vec[3] = 0.0f;
    Vector_Normalize(basis[2], fwd_vec);
    basis[1][0] = 0.0f;
    basis[1][1] = 1.0f;
    basis[1][2] = 0.0f;
    basis[1][3] = 0.0f;
    Vector_Cross(basis[0], basis[1], basis[2]);
    sceVu0RotMatrixX(rot_mat, identity_matrix, pitch_angle);
    Matrix_Multiply(basis, basis, rot_mat);
    entity_act_h_transpose_matrix(bone_mat, &actor->model->bones[9]);
    Matrix_Multiply(basis, bone_mat, basis);
    entity_matrix_to_euler_yzx(euler, basis);
    for (i = 0; i < 4; i++) {
        entity_act_h_ease_angle_toward(&actor->model->bones[26].rot[i], euler[i], 1.0f);
        entity_act_h_ease_angle_toward(&actor->model->bones[10].rot[i], euler[i], 1.0f);
    }
}

void mapobj_flyer_set_goal_pos(MapObjBehavCtrl *ctrl, f32 pos_x, f32 pos_y, f32 pos_z) {
    ctrl->goal_pos[0] = pos_x;
    ctrl->goal_pos[1] = pos_y;
    ctrl->goal_pos[2] = pos_z;
}

void mapobj_flyer_set_orbit_goal(MapObjBehavCtrl *ctrl, f32 angle, f32 height, f32 radius) {
    f32 adj_angle = HALF_PI - angle;
    f32 goal[4];
    f32 *target = ctrl->target_pos;

    goal[0] = target[0] + radius * cosf(adj_angle);
    goal[1] = ctrl->target_pos[1] + height;
    goal[2] = ctrl->target_pos[2] + radius * sinf(adj_angle);
    entity_w46_h_clamp_and_check_pos(goal, ctrl, goal);
    mapobj_flyer_set_goal_pos(ctrl, goal[0], goal[1], goal[2]);
}
