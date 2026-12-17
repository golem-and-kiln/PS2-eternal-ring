/* Winged map object aiming, wing kinematics, and callbacks (0x0014D028 - 0x0014D380). */
#include <stdint.h>
#include "common.h"
#include "map_object/mapobj_ops.h"
#include "effect/effect_ops.h"
#include "math/vu0.h"
#include <libvu0.h>

extern void entity_act_c_step_ctrl_masked(MapObjCtrl *ctrl, s32 slot_mask);
extern s32 entity_act_c_blend_or_play(MapObjCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
// match: caller passes s32 args and ignores return value to match original codegen
extern void entity_w30_e_spawn_aimed_spell_at_offset(MapObjCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 offset_y, f32 offset_xz);
extern void entity_w31_a_update_actor_matrices(MapObjActor *actor);
extern void entity_aim_bone_clamped_deg(MapObjActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, MapObjBone *bone);
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat); // match: retail entity_matrix_to_euler_yzx takes 2 args
extern void map_w44_a_wing_nop(void);
extern s32 map_w31_b_select_action(MapObjCtrl *ctrl);
extern void map_w31_b_set_wing_bones_visible(MapObjActor *actor, s32 flag);
extern void map_w31_b_set_action_if_changed(MapObjCtrl *ctrl, void *handler);

void mapobj_winged_spawn_bone14_fx(MapObjCtrl *ctrl) {
    entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xAC, 1, ctrl->actor->model->bones[14].mat[3], 0.0f, 10.0f);
}

s32 mapobj_winged_toggle_shot_anim(s32 anim_id) {
    return (anim_id != 9) ? 9 : 8;
}

s32 mapobj_winged_blend_idle(MapObjCtrl *ctrl, s32 timer) {
    return entity_act_c_blend_or_play(ctrl, 0, 0, timer, 0x28, 0.08f, 1);
}

void mapobj_winged_update(MapObjCtrl *ctrl, MapObjActor *actor) {
    ctrl->phase_timer += 1;
    ctrl->wing_action_fn(ctrl, actor);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    if (ctrl->track_target != 0) {
        map_w31_b_set_wing_bones_visible(actor, 1);
        mapobj_winged_aim_bones(ctrl, actor);
    } else {
        map_w31_b_set_wing_bones_visible(actor, 0);
        entity_act_c_step_ctrl_masked(ctrl, 4);
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
    mapobj_winged_update_wings(actor, ctrl->wing_tilt);
}

void mapobj_winged_aim_bones(MapObjCtrl *ctrl, MapObjActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 4, 3, ctrl->target_pos, mapobj_winged_bone4_aim_limits, mapobj_winged_head_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 6, 5, ctrl->target_pos, mapobj_winged_mid_neck_aim_limits, mapobj_winged_bone6_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 7, 6, ctrl->target_pos, mapobj_winged_head_aim_limits_c, mapobj_winged_head_aim_rate_2);
    entity_w31_a_update_actor_matrices(actor);
}

void mapobj_winged_update_wings(MapObjActor *actor, f32 tilt) {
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
    Vector_Cross(basis, basis[1], basis[2]);
    sceVu0RotMatrixX(rot_mat, identity_matrix, tilt);
    Matrix_Multiply(basis, basis, rot_mat);
    entity_act_h_transpose_matrix(bone_mat, &actor->model->bones[5]);
    Matrix_Multiply(basis, bone_mat, basis);
    entity_matrix_to_euler_yzx(euler, basis);
    for (i = 0; i < 4; i++) {
        entity_act_h_ease_angle_toward(&actor->model->bones[25].wing_rot[i], euler[i], 1.0f);
        entity_act_h_ease_angle_toward(&actor->model->bones[20].wing_rot[i], euler[i], 1.0f);
    }
}

void mapobj_winged_on_hit(MapObjCtrl *ctrl) {
    if (effect_sfx_and_step_motion((EffectController *)ctrl, 3, 1) != 0) {
        map_w31_b_select_action(ctrl);
    }
}

void mapobj_winged_nop(void) {
}

void mapobj_winged_on_damage(MapObjCtrl *ctrl, s32 hit_info) {
    if (ctrl->step_state == 0) {
        ctrl->track_target = 0;
        map_w31_b_set_action_if_changed(ctrl, map_w44_a_wing_nop);
    }
    effect_burst_run((EffectController *)ctrl, (void *)(intptr_t)hit_info);
}
