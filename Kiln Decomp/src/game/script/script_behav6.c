/* Script-driven boss entity idle and alert states (part 6: 0x0013C658 - 0x0013C6D8). */
#include "common.h"
#include "script/script_behav.h"

extern s32 entity_act_c_blend_or_play(ScriptBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_step_blend_and_play(ScriptBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(ScriptBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void collision_w42_i_boss_strike(void *ctrl, void *actor);
extern void collision_w29_d_boss_patrol(ScriptBehavCtrl *ctrl);
extern void collision_w31_f_set_track_flag(ScriptBehavCtrl *ctrl, s32 mode);

void script_behav_boss_idle(ScriptBehavCtrl *ctrl) {
    if (entity_w41_b_set_band_step_handler(ctrl, collision_w42_i_boss_strike, collision_w42_i_boss_strike, script_behav_boss_alert, script_behav_boss_alert, NULL) == 0) {
        collision_w31_f_set_track_flag(ctrl, 0);
        entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x14, 0.1f, 0);
    }
}

void script_behav_boss_alert(ScriptBehavCtrl *ctrl) {
    collision_w31_f_set_track_flag(ctrl, 2);
    if (entity_w41_b_set_band_step_handler(ctrl, collision_w42_i_boss_strike, collision_w42_i_boss_strike, NULL, NULL, collision_w29_d_boss_patrol) == 0) {
        entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0x5A, 1, 0.1f);
    }
}
