/* Effect-driven orb idle wait state (part 5: 0x00152A10 - 0x00152AC8). */
#include "common.h"
#include "effect/effect_behav.h"

extern s32 entity_rand_range(s32 min_val, s32 max_val);

extern s32 entity_ctrl_get_target_band(EffectBehavCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_w39_e_orb_sweep_attack(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
extern void map_orb_hover_burst_step(EffectBehavCtrl *ctrl, EffectBehavActor *actor);

void effect_orb_idle_wait(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->wait_limit = entity_rand_range(0x78, 0x12C);
        ctrl->step_state++;
    }
    effect_orb_steer_hover(ctrl, actor);
    if (entity_ctrl_get_target_band(ctrl) < 2) {
        entity_w31_d_queue_step_handler(ctrl, map_orb_hover_burst_step);
    } else if (ctrl->step_timer > ctrl->wait_limit) {
        entity_w31_d_queue_step_handler(ctrl, map_w39_e_orb_sweep_attack);
    }
}
