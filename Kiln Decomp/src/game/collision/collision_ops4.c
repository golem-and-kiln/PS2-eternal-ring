/* Colossus sleep and alert walk states (0x001433C0 - 0x00143420). */
#include "common.h"
#include "collision/collision_ops.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b6b0(void *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void collision_colossus_turn_alert_step(ColossusCtrl *ctrl, ColossusActor *actor);
extern void map_w37_d_colossus_hover_wait(ColossusCtrl *ctrl);

void colossus_idle_sleep(ColossusCtrl *ctrl) {
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 2, 1, 0.1f);
    entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, colossus_patrol_step, map_w37_d_colossus_hover_wait, colossus_hover_track, NULL);
}

void colossus_walk_alert(ColossusCtrl *ctrl) {
    entity_motion_op_b6b0(ctrl, 0xC, 1, 0.06f);
    entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, colossus_patrol_step, map_w37_d_colossus_hover_wait, colossus_hover_track, collision_colossus_turn_alert_step);
}
