/* Colossus hover tracking state (0x00143D00). */
#include "common.h"
#include "collision/collision_ops.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w37_d_colossus_hover_wait(ColossusCtrl *ctrl);
extern void map_w47_j_colossus_slam_attack(ColossusCtrl *ctrl, ColossusActor *actor);

void colossus_hover_track(ColossusCtrl *ctrl) {
    if ((entity_motion_op_b890(ctrl, 0xC, ctrl->step_timer, 0xA, 1, 0.3f) != 0) &&
        (ctrl->step_timer >= 0x3D)) {
        entity_w31_d_queue_step_handler(ctrl, map_w47_j_colossus_slam_attack);
    }
    entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, colossus_patrol_step, map_w37_d_colossus_hover_wait, NULL, colossus_idle_sleep);
}
