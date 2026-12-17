/* Map zone C guardian bone-aiming update (0x00150658 - 0x001507B3). */
#include "common.h"
#include "map/map_w47_a.h"
#include <libvu0.h>

extern void Vector_Copy(f32 *dst, f32 *src);
extern void entity_w31_a_update_actor_matrices(MapW47AActor *actor);
extern void entity_aim_bone_clamped_deg(MapW47AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, MapW47AAimLimits *limits, f32 rate);
extern void entity_w31_a_build_bone_matrix(MapW47ABone *bone, sceVu0FMATRIX parent_mat);
extern void entity_aim_bone_rolled_deg(MapW47AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, MapW47AAimLimits *limits, f32 rate, f32 pitch_offset);
extern void entity_act_c_step_ctrl_masked(MapW47ACtrl *ctrl, s32 channel_mask);

void map_w47_a_guardian_aim_update(MapW47ACtrl *ctrl, MapW47AActor *actor) {
    f32 aim_pos[4];
    s32 i;
    s32 parent_idx;
    s32 bone_idx;

    if (ctrl->track_target != 0) {
        bone_idx = 4;
        parent_idx = 3;
        Vector_Copy(aim_pos, ctrl->target_pos);
        entity_w31_a_update_actor_matrices(actor);
        for (i = 0; i < 5; i++, bone_idx++, parent_idx++) {
            entity_aim_bone_clamped_deg(actor, bone_idx, parent_idx, aim_pos, &map_w47_a_guardian_aim_limits[i], map_guardian_bone_aim_rates[i]);
            entity_w31_a_build_bone_matrix(&actor->bones[bone_idx], actor->bones[parent_idx].mat);
        }
        entity_aim_bone_rolled_deg(actor, bone_idx, parent_idx, aim_pos, &map_w47_a_guardian_aim_limits[i], map_guardian_bone_aim_rates[i], -map_w47_a_guardian_aim_pitch_deg * ctrl->move_speed);
    } else {
        entity_act_c_step_ctrl_masked(ctrl, 2);
        entity_act_c_step_ctrl_masked(ctrl, 4);
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
}
