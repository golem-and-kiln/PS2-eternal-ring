/* Enemy flyer idle state (0x001483E8 - 0x0014846F). */
#include "common.h"
#include "enemy/enemy_behav.h"

// match: model_ops4.c declares void* for ctrl, matching EABI pointer shape
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w38_h_flyer_takeoff(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);

void enemy_flyer_idle(EnemyBehavCtrl *ctrl) {
    f32 speed = 0.15f;

    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_w41_b_set_band_step_handler(ctrl, map_w38_h_flyer_takeoff, map_w38_h_flyer_takeoff, map_w38_h_flyer_takeoff, map_w38_h_flyer_takeoff, NULL);
}
