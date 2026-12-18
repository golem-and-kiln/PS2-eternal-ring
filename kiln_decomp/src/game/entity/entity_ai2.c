/* Entity sentinel AI spawn wait, idle/attack, pursue, and update handlers. */
#include "common.h"
#include "entity/entity_ai.h"
#include "math/vu0.h"

// match: caller passes s32 args and ignores return value to match original codegen
extern void entity_w30_e_spawn_aimed_spell_at_offset(EntityAiCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 offset_y, f32 offset_xz);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_act_h_rand_signed_range_f32(f32 base_val, f32 range_val);
// match: caller passes target pos and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(EntityAiCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern f32 entity_w31_d_move_forward_xz_velocity(EntityAiCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(EntityAiCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(EntityAiCtrl *ctrl, void *handler);
extern s32 entity_act_d_has_parent_id(EntityAiCtrl *ctrl, s32 entity_id);

void entity_sentinel_spawn_wait(EntityAiCtrl *ctrl, EntityAiActor *target) {
    if (entity_act_d_has_parent_id(ctrl, 0x2E) == 0 || ctrl->parent->sub_flag != 0) {
        ctrl->flags &= ~4;
        entity_alloc_voice(ctrl, 2, 1, target->pos, 2500.0f);
        entity_w31_d_call_step_handler(ctrl, entity_sentinel_idle_or_attack);
    } else {
        ctrl->flags |= 4;
    }
}

void entity_sentinel_idle_or_attack(EntityAiCtrl *ctrl, EntityAiActor *target) {
    f32 pos[4];
    f32 fx_a;
    f32 fx_b;

    switch (ctrl->step_state) {
        case 0:
            entity_ai_set_sub_action(ctrl, entity_sentinel_pursue_action);
            ctrl->step_timer = 0;
            ctrl->wait_limit = entity_rand_range((s32)entity_sentinel_pursue_ticks_min, (s32)entity_sentinel_pursue_max_frames);
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            if (ctrl->step_timer > ctrl->wait_limit) {
                entity_ai_set_sub_action(ctrl, (EntityAiSubActionFn)(void *)entity_sentinel_stop_move);
                ctrl->step_state++;
                ctrl->step_timer = 0;
                ctrl->wait_limit = (s32)entity_sentinel_cast_wait_ticks;
            }
            break;
        case 2:
            if (ctrl->step_timer > ctrl->wait_limit) {
                Vector_Copy(pos, target->pos);
                pos[1] -= 45.0f;
                fx_a = entity_act_h_rand_signed_range_f32(0.0f, 30.0f);
                fx_b = entity_act_h_rand_signed_range_f32(0.0f, 0.0f);
                entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xAF, 0, pos, fx_a, fx_b);
                ctrl->step_state = 0;
            }
            break;
    }
}

void entity_sentinel_pursue_action(EntityAiCtrl *ctrl, EntityAiActor *target) {
    f32 delta[4];
    s32 action_state;
    s32 action_timer;

    Vector_Subtract(delta, ctrl->target_pos, target->pos);
    action_state = ctrl->action_timer;
    action_timer = ctrl->phase_timer;
    switch (action_state) {
        case 0:
            entity_ai_aim_at_target(ctrl, target, entity_sentinel_turn_rate);
            if (0.0f < delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) {
                action_state = 1;
            }
            break;
        case 1:
            if (0.0f < delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) {
                entity_ai_aim_at_target(ctrl, target, entity_sentinel_pursue_aim_rate);
            } else {
                action_timer = 0;
                action_state = 2;
                ctrl->hover_timer = entity_rand_range((s32)entity_sentinel_hover_min_frames, (s32)entity_sentinel_hover_ticks_max_2);
            }
            break;
        case 2:
            entity_w31_d_turn_toward_target(ctrl, entity_sentinel_turn_rate);
            if (ctrl->hover_timer < action_timer) {
                entity_sentinel_advance_offset(ctrl);
                action_timer = 0;
                action_state = 3;
                ctrl->hover_timer = entity_rand_range((s32)entity_sentinel_pause_min_frames, (s32)entity_sentinel_hover_ticks_max);
            }
            break;
        case 3:
            if (ctrl->hover_timer < action_timer) {
                action_state = 0;
            }
            break;
    }
    entity_w31_d_move_forward_xz_velocity(ctrl, entity_sentinel_forward_accel, entity_sentinel_pursue_max_speed);
    ctrl->action_timer = action_state;
    ctrl->phase_timer = action_timer;
}

void entity_sentinel_stop_move(EntityAiCtrl *ctrl) {
    entity_w31_d_scale_velocity_and_move(ctrl, entity_sentinel_stop_vel_decay);
}

void entity_sentinel_nop(void) {
}

void entity_sentinel_update(EntityAiCtrl *ctrl, EntityAiActor *actor) {
    ctrl->phase_timer++;
    ctrl->sub_action(ctrl, actor);
    entity_clamp_arena_pos(actor);
}
