/* Effect-driven creature flap wave and orb entry helpers (part 4: 0x001528E0 - 0x00152980). */
#include "common.h"
#include "effect/effect_behav.h"
#include <math.h>

extern s32 entity_act_c_get_anim_duration(EffectBehavActor *actor, s32 param);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void effect_orb_init(EffectBehavCtrl *ctrl, EffectBehavActor *actor);

f32 effect_behav_calc_flap_wave(EffectBehavCtrl *ctrl) {
    EffectBehavActor *actor = ctrl->actor;
    EffectBehavModel *model = actor->model;
    u8 anim_phase = model->bones[40].anim_phase;
    u16 state_id = model->bones[40].state_id;
    s32 period = entity_act_c_get_anim_duration(actor, anim_phase);

    if ((s32)state_id > period / 2) {
        return 0.0f;
    }
    return sinf((((f32)state_id * -3.1415927f) / (f32)period) * 0.5f);
}

void effect_orb_enter(EffectBehavCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, effect_orb_init);
}
