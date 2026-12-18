/* Effect-driven creature behavior state machines (part 1: 0x00151D00 - 0x001520F0). */
#include "common.h"
#include "effect/effect_behav.h"

extern s32 entity_rand_range(s32 min_val, s32 max_val);

extern s32 entity_play_actor_anim(EffectBehavActor *actor, s32 param1, s32 param2, s32 param3);
extern s32 entity_act_c_blend_channels(EffectBehavCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
// match: speed precedes unused in retail register allocation for hover_cycle
extern s32 entity_act_c_blend_or_play(EffectBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(EffectBehavActor *actor, s32 channel, s32 anim_id);
// match: non-void return avoids reusing $v0 for step_state increment
extern s32 entity_play_sfx_channel(void *ctrl, s32 mode, f32 scale);
extern f32 entity_w31_d_turn_toward_target(EffectBehavCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_w47_a_spawn_splash_fx(EffectBehavCtrl *ctrl, EffectBehavActor *actor);

void effect_behav_emerge_step(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            ctrl->action_timer = entity_rand_range(3, 5);
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            if (entity_act_c_blend_channels(ctrl, 3, 9, ctrl->step_timer, (s16)effect_behav_emerge_blend_frames_2, 0, effect_emerge_anim_speed) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
            break;
        case 2:
            if ((f32)actor->model->bones[40].state_id == effect_behav_emerge_splash_frame) {
                map_w47_a_spawn_splash_fx(ctrl, actor);
                ctrl->step_state++;
            }
            break;
        case 3:
            if (entity_act_c_is_anim_finished(actor, 0, 9) != 0) {
                if (--ctrl->action_timer > 0) {
                    ctrl->step_timer = 0;
                    ctrl->step_state = 1;
                } else {
                    ctrl->step_timer = 0;
                    ctrl->step_state++;
                }
            }
            break;
        case 4:
            if (entity_act_c_blend_channels(ctrl, 7, 0, ctrl->step_timer, (s16)effect_behav_emerge_blend_frames, 1, effect_emerge_anim_blend_speed) != 0) {
                entity_w31_d_queue_step_handler(ctrl, effect_behav_raise_head);
            }
            break;
    }
    entity_w31_d_turn_toward_target(ctrl, effect_behav_emerge_turn_rate);
}

void effect_behav_raise_head(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    s16 state = ctrl->step_state;

    switch (state) {
        case 0:
            ctrl->track_target = 0;
            if (entity_act_c_blend_channels(ctrl, 5, 0xC, ctrl->step_timer, 0x1E, 0, 0.2f) != 0) {
                entity_play_sfx_channel(ctrl, 3, map_winged_flap_sfx_range);
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
            break;
        case 1:
            if (ctrl->step_timer == 0x3F) {
                entity_play_sfx_channel(ctrl, 3, map_winged_flap_sfx_range);
            }
            if (entity_act_c_is_anim_finished(actor, 0, 0xC) != 0) {
                ctrl->track_target = state;
                entity_w31_d_queue_step_handler(ctrl, effect_behav_hover_cycle);
            }
            break;
    }
}

void effect_behav_hover_cycle(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    f32 wave;

    switch (ctrl->step_state) {
        case 0:
            ctrl->velocity[1] = 0.0f;
            ctrl->step_state++;
            ctrl->track_target = 0;
            /* fallthrough */
        case 1:
            entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0xA, 0.2f, 0);
            if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0xA, 0.2f, 1) != 0) {
                ctrl->step_state++;
                ctrl->velocity[1] = effect_behav_hover_init_vel_y;
                ctrl->accel_y = effect_flap_accel_y;
                ctrl->step_timer = 0;
            }
            break;
        case 2:
            wave = effect_behav_calc_flap_wave(ctrl);
            ctrl->velocity[1] += effect_behav_hover_flap_lift * wave;
            if (entity_act_c_is_anim_finished(actor, 0, 0xA) != 0) {
                entity_play_actor_anim(actor, 0, 1, 1);
            }
            if (actor->pos[1] < -effect_behav_hover_ceiling_y && wave < -0.68f) {
                entity_w31_d_queue_step_handler(ctrl, effect_behav_dive_finish);
            }
            break;
    }
    ctrl->velocity[1] += effect_flap_accel_y;
    actor->pos[1] += ctrl->velocity[1];
}
