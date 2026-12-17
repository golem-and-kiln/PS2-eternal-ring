/* Flyer/drake motion and breath attack updates, plus pulsing, drifting, and spiral particle effects. */
#include "common.h"
#include "map_object/mapobj_flyer_and_fx.h"
#include <math.h>

extern void entity_act_c_advance_ctrl_masked(MapObjBehavCtrl *ctrl, s32 channel_mask, s32 step_delta);
extern s32 entity_act_c_blend_or_play(MapObjBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend,
                                      f32 blend_speed, s32 loop);
extern s32 entity_act_c_get_anim_duration(MapObjBehavActor *actor, s32 anim_id);
extern s32 entity_act_c_is_anim_finished(MapObjBehavActor *actor, s32 channel, s32 anim_id);
extern void entity_act_c_step_ctrl_masked(MapObjBehavCtrl *ctrl, s32 channel_mask);
extern f32 entity_act_d_sin_quarter_turn(s32 elapsed, s32 duration);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
extern void entity_aim_bone_clamped_deg(MapObjBehavActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
                                        f32 *limits_deg, f32 rate);
// match: retail caller passes pos and volume args for sound_ops_a_play_se_3d_loop
extern u8 entity_alloc_voice(MapObjBehavCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(MapObjBehavCtrl *ctrl, s32 stop_flag);
extern s32 entity_play_sfx_channel_default(MapObjBehavCtrl *ctrl, s32 channel);
extern s32 entity_play_sfx_channel(MapObjBehavCtrl *ctrl, s32 channel, f32 volume);
extern void entity_turn_toward_pos(MapObjBehavCtrl *ctrl, f32 *target_pos, f32 turn_rate);
extern void entity_w31_a_update_actor_matrices(MapObjBehavActor *actor);
extern s32 entity_w31_d_queue_step_handler(MapObjBehavCtrl *ctrl, void *handler);

void mapobj_flyer_update(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor) {
    ctrl->velocity[1] += mapobj_flyer_vel_y_step;
    if (mapobj_flyer_max_rise_vel < ctrl->velocity[1]) {
        ctrl->velocity[1] = mapobj_flyer_max_rise_vel;
    }
    if (ctrl->velocity[1] < -mapobj_flyer_max_fall_vel) {
        ctrl->velocity[1] = -mapobj_flyer_max_fall_vel;
    }
    actor->pos[1] += ctrl->velocity[1];

    entity_act_h_ease_f32_clamped(&actor->pos[0], ctrl->goal_pos[0], mapobj_flyer_pos_ease_factor,
                                  mapobj_flyer_pos_ease_max_step);
    entity_act_h_ease_f32_clamped(&actor->pos[1], ctrl->goal_pos[1], mapobj_flyer_pos_ease_factor,
                                  mapobj_flyer_pos_ease_max_step);
    entity_act_h_ease_f32_clamped(&actor->pos[2], ctrl->goal_pos[2], mapobj_flyer_pos_ease_factor,
                                  mapobj_flyer_pos_ease_max_step);

    actor->model->bones[20].visible = (u8)ctrl->move_active;
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_advance_ctrl_masked(ctrl, 2, (s32)mapobj_flyer_wing_anim_step);

    actor->model->bones[1].rot[2] = ctrl->roll_or_aim_x;
    if (ctrl->roll_or_aim_x != 0.0f) {
        entity_act_h_ease_angle_toward(&ctrl->roll_or_aim_x, 0.0f, 20.0f);
    }

    if (ctrl->move_active != 0) {
        entity_w31_a_update_actor_matrices(actor);
        entity_aim_bone_clamped_deg(actor, 0x14, 9, ctrl->target_pos, mapobj_flyer_head_aim_limits_deg, 10.0f);
    }

    mapobj_flyer_tilt_wings(actor, (mapobj_flyer_wing_tilt_deg * PI) / 180.0f);
    ctrl->motion_timer_a += 1;
    ctrl->motion_timer_b += 1;
    ctrl->action_timer -= 1;
}

f32 mapobj_flyer_get_flap_phase(MapObjBehavCtrl *ctrl, s32 play_sfx) {
    MapObjBehavActor *actor = ctrl->actor;
    u16 anim_frame;
    s32 duration;

    if ((s32)actor->anim_channel != (s32)ctrl->track_active) {
        return 0.0f;
    }

    anim_frame = actor->model->bones[10].state_id;
    if ((play_sfx != 0) && (anim_frame == 0x14)) {
        entity_play_sfx_channel_default(ctrl, 2);
    }

    duration = entity_act_c_get_anim_duration(ctrl->actor, ctrl->track_active);
    return (2.0f * ((f32)anim_frame / (f32)duration)) - 1.0f;
}

void mapobj_drake_breath_attack(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor) {
    u16 anim_frame = actor->model->bones[3].state_id;

    switch (ctrl->step_state) {
    case 0:
        mapobj_drake_set_aim_target(ctrl, 0.0f);
        if (entity_act_c_blend_or_play(ctrl, 0, 2, ctrl->step_timer, 2, 0.5f, 0) != 0) {
            entity_play_sfx_channel(ctrl, 3, 100000.0f);
            ctrl->step_state += 1;
        }
        break;
    case 1:
        if (anim_frame >= 0x1F) {
            ctrl->step_state += 1;
            ctrl->goal_pos[2] = -mapobj_drake_breath_aim_drop_offset;
        }
        break;
    case 2: {
        f32 aim_pos[4];

        aim_pos[0] = ctrl->roll_or_aim_x;
        aim_pos[1] = ctrl->goal_pos[0];
        aim_pos[2] = ctrl->goal_pos[1];
        aim_pos[3] = 0.0f;
        entity_turn_toward_pos(ctrl, aim_pos, 25.0f);
        if (anim_frame >= 0x46) {
            ctrl->goal_pos[2] = 0.0f;
            if (anim_frame >= 0x64) {
                entity_alloc_voice(ctrl, 4, 0x7F, actor->model->bones[8].mat[3], 10000.0f);
                ctrl->step_timer = 0;
                ctrl->step_state += 1;
            }
            ctrl->breath_scale = entity_act_d_sin_quarter_turn((s32)anim_frame - 0x46, 0x1E);
        }
        break;
    }
    case 3:
        if ((s32)mapobj_drake_breath_aim_start_tick < ctrl->step_timer) {
            ctrl->track_active = 1;
            mapobj_drake_set_aim_target(ctrl, 0.0f);
        }
        if (ctrl->step_timer < (s32)mapobj_drake_breath_emit_end_tick) {
            mapobj_drake_emit_breath(ctrl, actor);
        } else {
            entity_act_h_ease_f32_clamped(&ctrl->breath_scale, 0.0f, 0.2f, 999.0f);
            entity_free_voice(ctrl, 1);
            ctrl->track_active = 0;
        }
        if (entity_act_c_is_anim_finished(actor, 0, 2) != 0) {
            entity_w31_d_queue_step_handler(ctrl, mapobj_drake_idle);
        }
        break;
    }
}

void mapobj_effect_scale_pulse_init_active(MapObjActBEffect *effect) {
    f32 base_scale = effect->scale[1];

    effect->active = 1;
    effect->timer = 2;
    effect->osc_amp = (effect->scale[0] - base_scale) * 0.5f;
    effect->scale[0] = base_scale;
    effect->osc_base = base_scale;
    effect->flags &= (u8)(effect_particle_params.tag_low | ~1);
    effect->scale[2] = base_scale;
}

void mapobj_effect_scale_pulse_update(MapObjActBEffect *effect) {
    u32 phase;
    f32 scale_val;

    effect->timer = 2;
    phase = game_frame_counter % (u32)effect->hold_len;
    scale_val = effect->osc_base + (effect->osc_amp * sinf(((f32)phase / (f32)effect->hold_len) * TWO_PI));
    effect->scale[1] = scale_val;
    effect->scale[0] = scale_val;
    effect->scale[2] = scale_val;
}

void mapobj_effect_scale_pulse_init_inactive(MapObjActBEffect *effect) {
    f32 base_scale = effect->scale[1];

    effect->timer = 2;
    effect->active = 0;
    effect->osc_amp = (effect->scale[0] - base_scale) * 0.5f;
    effect->scale[0] = base_scale;
    effect->osc_base = base_scale;
    effect->flags &= (u8)(effect_particle_params.tag_low | ~1);
    effect->scale[2] = base_scale;
}

void mapobj_effect_drift_fade_update(MapObjActBEffect *effect) {
    u32 timer = effect->timer;
    f32 scale_val;

    effect->color[0] -= effect->color[0] / (f32)timer;
    effect->color[1] -= effect->color[1] / (f32)timer;
    effect->color[2] -= effect->color[2] / (f32)timer;
    if (effect->color[3] < effect->alpha_limit) {
        effect->color[3] += 4.0f;
    }

    effect->motion.vel[0] = (effect->motion.vel[0] * 0.99f) - mapobj_effect_drift_wind_vel[0];
    effect->motion.vel[1] += 0.016f;
    effect->motion.vel[2] = (effect->motion.vel[2] * 0.99f) - mapobj_effect_drift_wind_vel[2];

    effect->pos[0] -= effect->motion.vel[0];
    effect->pos[1] -= effect->motion.vel[1];
    effect->pos[2] -= effect->motion.vel[2];

    scale_val = effect->scale[0] + effect->drag;
    effect->scale[2] = scale_val;
    effect->scale[0] = scale_val;
    effect->scale[1] = scale_val;
}

void mapobj_effect_spiral_rise_update(MapObjActBEffect *effect) {
    u32 timer;
    f32 scale_val;

    effect->rot[1] += effect->motion.spiral.yaw_vel;
    effect->rot[1] -= (effect->rot[1] > PI) ? TWO_PI : ((effect->rot[1] < -PI) ? -TWO_PI : 0.0f);
    effect->drag += effect->alpha_limit;

    if (effect->timer > (u32)effect->variant) {
        effect->osc_base += effect->osc_amp;
    }
    effect->speed += effect->osc_base;
    effect->pos[1] += effect->drag;

    if ((effect->sub_mode & 0xF0) != 0) {
        effect->pos[0] = game_camera[0] + (effect->speed * sinf(effect->rot[1]));
        effect->pos[2] = game_camera[2] + (effect->speed * cosf(effect->rot[1]));
    } else {
        effect->pos[0] = effect->motion.spiral.center_x + (effect->speed * sinf(effect->rot[1]));
        effect->pos[2] = effect->motion.spiral.center_z + (effect->speed * cosf(effect->rot[1]));
    }

    timer = effect->timer;
    effect->color[0] -= effect->color[0] / (f32)timer;
    effect->color[1] -= effect->color[1] / (f32)timer;
    effect->color[2] -= effect->color[2] / (f32)timer;

    switch (effect->sub_mode & 0xF) {
    case 1:
        if (timer < (u32)effect->scale_delay) {
            effect->step_count += effect->step_inc;
        }
        break;
    case 0:
        if ((u32)effect->scale_delay < timer) {
            effect->step_count += effect->step_inc;
        }
        break;
    }

    scale_val = (f32)effect->step_count / 1000.0f;
    effect->scale[0] = scale_val;
    effect->scale[2] = scale_val;
    effect->scale[1] = scale_val;
}
