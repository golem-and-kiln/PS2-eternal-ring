/* Effect part-masked motion, orb charge/init, and altar gem convergence handlers. */
#include "common.h"
#include "effect/effect_orb_altar.h"
#include <math.h>
#include <stdlib.h>

s32 effect_step_part_motion(EffectOrbAltarCtrl *ctrl, s32 anim_base, s32 part_mask) {
    s32 all_done;
    s32 channel;

    if (ctrl->step_state == 0) {
        s32 next_choice;

        if (ctrl->prev_handler == ctrl->on_hit_a || ctrl->prev_handler == ctrl->on_hit_b) {
            next_choice = ctrl->action_idx + 1;
        } else {
            next_choice = rand();
        }
        ctrl->step_state++;
        ctrl->action_idx = next_choice % 3;
        entity_free_voice(ctrl, 0);
        return 0;
    }

    all_done = 1;
    for (channel = 0; channel < 7; channel++) {
        if ((part_mask >> channel) & 1) {
            s32 anim_id = (((u8)ctrl->action_idx) + anim_base) & 0xFF;

            if (entity_act_c_blend_or_play(ctrl, channel, anim_id, ctrl->step_timer, 0x1E, 0.1f, 0) == 0) {
                all_done = 0;
            }
        }
    }
    return all_done;
}

void effect_beam_idle_wait(EffectOrbAltarCtrl *ctrl) {
    if (ctrl->step_state == 0 && ctrl->step_timer >= 0x79) {
        effect_beam_play_voice(ctrl, 0, 0x7F);
        ctrl->step_state++;
    }
    entity_act_c_blend_channels(ctrl, 7, 0, ctrl->step_timer, 0xA, 1, 0.3f);
}

void effect_orb_init(EffectOrbAltarCtrl *ctrl, void *actor_arg) {
    EffectOrbAltarModel *model;

    entity_init_actor_anim_pose(actor_arg);
    model = ctrl->actor->model;
    ctrl->on_update = effect_orb_update;
    ctrl->on_hit_check = effect_orb_check_child_hit;
    ctrl->on_hit_b = effect_orb_on_hit;
    ctrl->on_damage = effect_orb_on_damage;
    ctrl->spawn_slot = 0;
    ctrl->on_hit_a = effect_orb_on_hit;
    model->bones[5].visible = 1;
    ctrl->flags |= 8;
    ctrl->actor->clip_dist = 1100.0f;
    effect_orb_choose_mode(ctrl);
}

void effect_orb_charge_attack(EffectOrbAltarCtrl *ctrl, EffectOrbAltarActor *actor) {
    f32 local_offset[4];
    f32 strafe_vel[4];
    f32 forward_dot;
    f32 speed_xz;
    s32 i;

    switch (ctrl->step_state) {
        case 0:
            entity_alloc_voice(ctrl, 2, 0x7F, actor->pos, 2500.0f);
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            ctrl->wait_limit = (s16)entity_rand_range((s32)effect_orb_charge_wait_min, (s32)effect_orb_charge_wait_max);
            ctrl->step_timer = 0;
            ctrl->step_state++;
            /* fallthrough */
        case 2:
            effect_orb_steer_hover(ctrl, actor);
            if (ctrl->wait_limit < ctrl->step_timer) {
                entity_set_velocity_toward(ctrl, ctrl->target_pos, effect_orb_dash_speed);
                ctrl->hit_applied = 0;
                ctrl->step_state++;
            }
            break;
        case 3:
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
            entity_world_to_actor_local_neg_xz(local_offset, actor, ctrl->target_pos);
            local_offset[1] += 50.0f;
            for (i = 0; i < 3; i++) {
                strafe_vel[i] = (local_offset[i] >= 0.0f) ? effect_orb_dash_accel : -effect_orb_dash_accel;
            }
            entity_w31_d_move_local_velocity(ctrl, strafe_vel, effect_orb_dash_max_speed);
            entity_act_h_ease_f32_clamped(&actor->pos[1], ctrl->target_pos[1] + 50.0f, effect_orb_hover_ease_rate, effect_orb_hover_ease_max);
            forward_dot = (ctrl->velocity[0] * actor->forward[0]) + (ctrl->velocity[2] * actor->forward[2]);
            if (forward_dot >= 0.0f) {
                ctrl->step_state = 1;
            } else {
                speed_xz = sqrtf((ctrl->velocity[0] * ctrl->velocity[0]) + (ctrl->velocity[2] * ctrl->velocity[2]));
                if (effect_orb_hit_min_speed <= speed_xz && ctrl->hit_applied == 0 && entity_try_apply(ctrl, 2) != 0) {
                    ctrl->hit_applied = 1;
                }
            }
            break;
    }
}

void effect_altar_gem_gather(EffectOrbAltarEmitEffect *effect) {
    f32 target_left[4];
    f32 target_right[4];
    f32 target_y;
    f32 *target_pos;
    s32 slot_idx;
    s32 group_base;
    s32 i;

    target_y = (f32)(effect_altar_slot_target_y_base - (f64)(f32)(0x96U - effect->timer));
    target_left[0] = -80.0f;
    target_left[1] = target_y;
    target_left[2] = 275.668f;
    target_left[3] = 1.0f;
    target_right[0] = 80.0f;
    target_right[1] = target_y;
    target_right[2] = 275.668f;
    target_right[3] = 1.0f;

    slot_idx = effect->slot_index;
    entity_altar_gem_slots[slot_idx].pos[1] -= 1.0f;
    group_base = (slot_idx < 3) ? 0 : 3;
    target_pos = (slot_idx < 3) ? target_left : target_right;

    for (i = group_base; i < group_base + 3; i++) {
        if (slot_idx != i && entity_altar_gem_slots[i].gem_id != 0) {
            item_spawn_dist_spark(entity_altar_gem_slots[slot_idx].pos, entity_altar_gem_slots[i].pos);
        }
    }

    if (effect->timer != 0) {
        f32 inv_timer = (f32)effect->timer;

        for (i = 0; i < 3; i++) {
            entity_altar_gem_slots[slot_idx].pos[i] += (target_pos[i] - entity_altar_gem_slots[slot_idx].pos[i]) / inv_timer;
        }
    }

    if (effect->timer == 1) {
        effect->phase = effect->timer;
        effect->timer = 0x14A;
    }
}

void effect_altar_gem_converge(EffectOrbAltarEmitEffect *effect) {
    static const u32 flash_thresholds[2] = { 0x50U, 0x3CU };
    const f64 flash_scales[2] = { effect_altar_flash_scale_outer, effect_altar_flash_scale_inner };
    EffectOrbAltarVec4 center_pos;
    EffectOrbAltarVec4 vel;
    EffectOrbAltarVec4 scale;
    EffectOrbAltarVec4 color;
    s32 slot_idx;
    s32 i;

    center_pos.vec[0] = 0.0f;
    center_pos.vec[1] = -165.45f;
    center_pos.vec[2] = 275.668f;
    center_pos.vec[3] = 1.0f;
    vel.vec[0] = 0.0f;
    vel.vec[1] = 0.0f;
    vel.vec[2] = 0.0f;
    vel.vec[3] = 1.0f;
    scale = mapobj_unit_vec4;
    color = enemy_particle_default_color;

    if (effect->timer - 0x79U < 0xB3U) {
        item_spawn_dist_spark(entity_altar_gem_slots[effect->slot_index].pos, center_pos.vec);
        if (effect->timer < 0x10EU) {
            f32 inv_step = (f32)(effect->timer - 0x78U);

            slot_idx = effect->slot_index;
            for (i = 0; i < 3; i++) {
                entity_altar_gem_slots[slot_idx].pos[i] += (center_pos.vec[i] - entity_altar_gem_slots[slot_idx].pos[i]) / inv_step;
            }
        }
    }

    slot_idx = effect->slot_index;
    if (effect->timer == (u32)((slot_idx * 4) + 0x5A) || effect->timer == (u32)((slot_idx * 8) + 0x50)) {
        s32 palette_idx = rand() % 6;
        f32 rand_angle = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) + (-3.1415927410125732f);
        s8 gem_element;

        effect_particle_params.life = effect->timer;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_00 = 0.6f;
        vel.vec[2] = rand_angle;
        effect_particle_extra.param_04 = 0.05f;
        effect_particle_extra.param_10 = 0.04908738657832146f;
        menu_spell_get_palette_color(color.vec, palette_idx, 1.0f);
        gem_element = ((s8 *)magic_info_table)[entity_altar_gem_slots[effect->slot_index].gem_id << 7];
        menu_spell_get_palette_color(effect_particle_extra.color, gem_element, 1.5f);
        scale.vec[0] = 0.75f;
        scale.vec[2] = 0.75f;
        effect_spawn_particle(0x21, 0xF, center_pos.vec, vel.vec, scale.vec, color.vec);
    }

    for (i = 0; i < 2; i++) {
        u32 threshold = flash_thresholds[i];

        if (effect->timer < threshold) {
            u32 remaining = threshold - effect->timer;
            f32 scale_val = (f32)((f64)(f32)(remaining * remaining) * flash_scales[i]);
            f32 color_val = ((f32)remaining / (f32)threshold) * 255.0f;

            effect_particle_params.life = 1;
            effect_particle_params.ctrl = 0;
            effect_particle_params.fade = 0;
            scale.vec[0] = scale_val;
            scale.vec[1] = scale_val;
            scale.vec[2] = scale_val;
            color.vec[0] = color_val;
            color.vec[1] = color_val;
            color.vec[2] = color_val;
            effect_spawn_particle(0x22, 9, center_pos.vec, vel.vec, scale.vec, color.vec);
        }
    }
}
