/* Effect-driven creature behavior state machines (part 2: 0x001520F0 - 0x001524D8). */
#include "common.h"
#include "effect/effect_behav.h"
#include "math/vu0.h"

// match: retail callers pass extra pos and volume args ignored by entity_alloc_voice
extern u8 entity_alloc_voice(EffectBehavCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(EffectBehavCtrl *ctrl, s32 stop_flag);

extern void entity_act_c_step_ctrl_masked(EffectBehavCtrl *ctrl, s32 slot);
extern s32 entity_act_c_blend_channels(EffectBehavCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern void entity_w31_a_update_actor_matrices(EffectBehavActor *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
// match: non-void return avoids reusing $v0 for step_state increment
extern s32 entity_play_sfx_channel(void *ctrl, s32 mode, f32 scale);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void entity_act_e_deactivate(EffectBehavCtrl *ctrl);
extern void map_w30_d_dive_reset(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
extern void map_winged_play_flap_sfx(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
extern void *shockwave_spawn(s32 kind, f32 *pos, f32 *rot, s32 param, f32 scale_a, f32 scale_b);

void effect_behav_dive_finish(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    f32 pos[4];

    switch (ctrl->step_state) {
        case 0:
            entity_alloc_voice(ctrl, 5, 0x7F, actor->pos, effect_dive_voice_and_height_limit);
            entity_act_c_blend_channels(ctrl, 7, 1, ctrl->step_timer, 0x14, 0, 0.2f);
            ctrl->step_state++;
            ctrl->action_timer = 0;
            ctrl->accel_y = effect_dive_gravity;
            ctrl->step_timer = 0;
            /* fallthrough */
        case 1:
            if (ctrl->velocity[1] < 0.0f) {
                ctrl->velocity[1] *= 0.9f;
            }
            entity_act_h_ease_angle_toward(&actor->rot[0], 3.1241393f, effect_dive_pitch_ease_rate);
            if (actor->pos[1] > player_tilt_angle[0]) {
                if (effect_behav_dive_fx_delay_ticks < (f32)(++ctrl->action_timer)) {
                    effect_behav_copy_spawn_pos(pos, ctrl, ctrl->sub.spawn_slot);
                    shockwave_spawn(3, pos, actor->rot, (s32)effect_behav_dive_wave_ticks, effect_behav_dive_fx_scale_a, effect_dive_fx_scale_b);
                    ctrl->step_state++;
                }
            }
            break;
        case 2:
            if (actor->pos[1] > player_tilt_angle[0] + effect_dive_voice_and_height_limit) {
                entity_free_voice(ctrl, 1);
                entity_w31_d_queue_step_handler(ctrl, map_w30_d_dive_reset);
            }
            break;
    }
    ctrl->velocity[1] += effect_dive_gravity;
    actor->pos[1] += ctrl->velocity[1];
}

void effect_behav_primary_update(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_w31_a_update_actor_matrices(ctrl->actor);
    if (ctrl->track_target != 0) {
        effect_behav_set_neck_visible(actor, 1);
        effect_behav_aim_neck_bones(ctrl, actor);
    } else {
        effect_behav_set_neck_visible(actor, 0);
        entity_act_c_step_ctrl_masked(ctrl, 4);
    }
    if (!(ctrl->flags & 0x40) && entity_w31_d_get_step_handler(ctrl) != effect_behav_dive_finish) {
        effect_behav_aim_wing_bones(actor, 0.0f);
        map_winged_play_flap_sfx(ctrl, actor);
    }
    entity_act_c_step_ctrl_masked(ctrl, 2);
    if (ctrl->phase != 0) {
        Vector_Add(actor->pos, actor->pos, actor->model->bones[0].local_pos);
        actor->model->bones[0].local_pos[0] = 0.0f;
        actor->model->bones[0].local_pos[1] = 0.0f;
        actor->model->bones[0].local_pos[2] = 0.0f;
    }
    ctrl->phase = 0;
}

void effect_behav_retract_step(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            entity_free_voice(ctrl, 0);
            ctrl->track_target = 0;
            entity_play_sfx_channel(ctrl, 1, map_winged_flap_sfx_range);
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            if (entity_act_c_blend_channels(ctrl, 7, 2, ctrl->step_timer, 0x3C, 0, 0.15f) != 0) {
                ctrl->step_state++;
                ctrl->param_b4 = 0.3f;
                ctrl->accel_y = effect_behav_retract_accel_y;
                ctrl->velocity[1] = 0.0f;
            }
            break;
        case 2:
            ctrl->velocity[1] += effect_behav_retract_accel_y;
            actor->pos[1] += ctrl->velocity[1];
            if (actor->pos[1] > player_tilt_angle[0] + effect_dive_voice_and_height_limit) {
                entity_act_e_deactivate(ctrl);
            }
            break;
    }
    entity_act_h_ease_angle_toward(&actor->rot[0], 3.1241393f, 25.0f);
}
