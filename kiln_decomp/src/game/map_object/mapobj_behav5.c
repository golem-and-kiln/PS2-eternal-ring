/* Drake aim target, breath emission, and leap movement helpers (0x0014FBA0 - 0x0014FE00). */
#include "common.h"
#include "map_object/mapobj_behav.h"
#include "entity/entity_ctrl.h"
#include "math/vu0.h"
#include <libvu0.h>

extern void entity_actor_move_strafe(MapObjBehavActor *actor, f32 strafe_speed, f32 forward_speed);
extern s32 entity_motion_op_b890(MapObjBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed); // match: retail caller passes 6 args
extern f32 Vec_DistanceXZ(f32 *from_pos, f32 *to_pos);

extern void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, MapObjBehavBone *bone, f32 angle);

void mapobj_drake_set_aim_target(MapObjBehavCtrl *ctrl, f32 y_offset) {
    f32 *target = ctrl->target_pos;

    ctrl->aim_active = 1;
    ctrl->roll_or_aim_x = target[0];
    ctrl->goal_pos[0] = target[1];
    ctrl->goal_pos[1] = target[2];
    ctrl->goal_pos[2] = y_offset;
}

void mapobj_drake_emit_breath(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor) {
    sceVu0FMATRIX mats[2];
    f32 dir[4];

    entity_act_h_rot_matrix_x(mats[1], &actor->model->bones[8], ((mapobj_drake_breath_pitch_deg * PI) / 180.0f) * ctrl->breath_scale);
    Vector_Scale(dir, mats[1][2], -1.0f);
    entity_ctrl_spawn_bone_offset_fx((EntityCtrl *)ctrl, 0xA8, 0, 8, dir, mapobj_drake_breath_offset_y, mapobj_drake_breath_offset_dist);
}

s32 mapobj_leap_move_step(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor, MapObjBehavMoveCfg *move_cfg) {
    ctrl->reset_flag = 0;
    switch (ctrl->step_state) {
    case 0:
        ctrl->start_pos[0] = actor->pos[0];
        ctrl->start_pos[1] = actor->pos[1];
        ctrl->start_pos[2] = actor->pos[2];
        Vector_Copy(ctrl->velocity, move_cfg->vel);
        ctrl->rise_accel = move_cfg->rise_accel;
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        entity_motion_op_b890(ctrl, move_cfg->rise_anim, ctrl->step_timer, 0xA, 0, 0.2f);
        ctrl->velocity[1] += ctrl->rise_accel;
        actor->pos[1] += ctrl->velocity[1];
        ctrl->height_offset += ctrl->velocity[1];
        entity_actor_move_strafe(actor, ctrl->velocity[0], ctrl->velocity[2]);
        if (ctrl->max_height <= actor->pos[1]) {
            actor->pos[1] = ctrl->max_height;
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        return 0;
    case 2:
        if (entity_motion_op_b890(ctrl, move_cfg->fall_anim, ctrl->step_timer, 0xA, 0, 0.2f) != 0) {
            f32 start_pos[4];

            start_pos[0] = ctrl->start_pos[0];
            start_pos[1] = ctrl->start_pos[1];
            start_pos[2] = ctrl->start_pos[2];
            start_pos[3] = 0.0f;
            move_cfg->dist_xz = Vec_DistanceXZ(start_pos, actor->pos);
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

s32 mapobj_behav_get_default_mode(void) {
    return 2;
}
