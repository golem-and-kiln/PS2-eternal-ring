/* Drake head/neck bone-aiming update (0x0014FA18 - 0x0014FBA0). */
#include "common.h"
#include "map/map_w38_j.h"
#include <libvu0.h>

extern void entity_act_c_step_ctrl_masked(MapW38JCtrl *ctrl, s32 channel_mask);
extern void entity_aim_bone_clamped_deg(MapW38JActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, MapW38JAimLimits *limits, f32 rate);
extern void entity_w31_a_build_bone_matrix(MapW38JBone *bone, sceVu0FMATRIX parent_mat);
extern void entity_w31_a_update_actor_matrices(MapW38JActor *actor);
extern void entity_aim_bone_rolled_deg(MapW38JActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, MapW38JAimLimits *limits, f32 rate, f32 pitch_offset);

void map_w38_j_drake_update(MapW38JCtrl *ctrl, MapW38JActor *actor) {
    f32 aim_pos[4];
    f32 *rates;
    s32 i;
    s32 parent_idx;
    s32 bone_idx;

    if (ctrl->aim_active != 0) {
        bone_idx = 4;
        parent_idx = 3;
        aim_pos[0] = ctrl->aim_pos[0];
        aim_pos[1] = ctrl->aim_pos[1] + ctrl->aim_y_offset;
        aim_pos[2] = ctrl->aim_pos[2];
        aim_pos[3] = 0.0f;
        entity_w31_a_update_actor_matrices(actor);
        if (ctrl->track_active != 0) {
            rates = map_drake_neck_aim_track_rates;
        } else {
            rates = map_w38_j_drake_idle_aim_rates;
        }
        for (i = 0; i < 4; i++, bone_idx++, parent_idx++) {
            entity_aim_bone_clamped_deg(actor, bone_idx, parent_idx, aim_pos, &drake_neck_aim_limits[i], rates[i]);
            entity_w31_a_build_bone_matrix(&actor->model->bones[bone_idx], actor->model->bones[parent_idx].mat);
        }
        entity_aim_bone_rolled_deg(actor, bone_idx, parent_idx, aim_pos, &drake_neck_aim_limits[i], rates[i], -mapobj_drake_breath_pitch_deg * ctrl->breath_scale);
    } else {
        entity_act_c_step_ctrl_masked(ctrl, 2);
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
}
