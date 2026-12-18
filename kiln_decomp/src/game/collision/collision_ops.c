/* Sentry scout idle, attack, and wait states (0x00142C38 - 0x00142F20). */
#include "common.h"
#include "collision/collision_ops.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b6b0(void *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);

extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller declares s32/void* without module-private EntityW31DStepFn typedef
extern s32 entity_w31_d_pick_step_handler(void *ctrl, s32 weight, void *handler_a, void *handler_b);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w31_j_sentry_action(SentryScoutCtrl *ctrl);
extern void map_sentry_strafe_fire_step(SentryScoutCtrl *ctrl, void *target);
extern s32 map_w48_b_sentry_fire_shot(SentryScoutCtrl *ctrl, s32 effect_id, s32 channel, s32 min_val, s32 max_val);

void sentry_scout_idle(SentryScoutCtrl *ctrl) {
    entity_motion_op_b6b0(ctrl, 8, 1, 0.05f);
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    if ((entity_w41_b_set_band_step_handler(ctrl, map_sentry_strafe_fire_step, map_sentry_strafe_fire_step, NULL, ctrl->on_defend, map_w31_j_sentry_action) == 0) &&
        (sentry_scout_cooldown_ready(ctrl) != 0)) {
        entity_w31_d_pick_step_handler(ctrl, (s32)sentry_scout_attack_a_chance, sentry_scout_attack_a, sentry_scout_attack_b);
    }
}

void sentry_scout_attack_a(SentryScoutCtrl *ctrl, SentryScoutActor *actor) {
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    switch (ctrl->step_state) {
    case 0:
        ctrl->wait_timer = 0;
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if ((entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x23, 0, 0.12f) != 0) &&
            (entity_motion_op_ba30(actor, 9) != 0)) {
            map_w48_b_sentry_fire_shot(ctrl, 0x8A, 0, 0x78, 0xF0);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        entity_w41_b_set_band_step_handler(ctrl, map_sentry_strafe_fire_step, map_sentry_strafe_fire_step, ctrl->on_attack, ctrl->on_defend, map_w31_j_sentry_action);
        break;
    }
}

void sentry_scout_attack_b(SentryScoutCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    switch (ctrl->step_state) {
    case 0:
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 0x28, 0, 0.12f) != 0) {
            entity_play_sfx_channel_default(ctrl, 2);
            map_w48_b_sentry_fire_shot(ctrl, 0x8C, 2, 0xB4, 0x12C);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        if (entity_ctrl_get_target_band(ctrl) < 2) {
            entity_w31_d_queue_step_handler(ctrl, map_sentry_strafe_fire_step);
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0x1F) {
            entity_w41_b_set_band_step_handler(ctrl, map_sentry_strafe_fire_step, map_sentry_strafe_fire_step, ctrl->on_attack, ctrl->on_defend, map_w31_j_sentry_action);
        }
        break;
    }
}

void sentry_scout_wait(SentryScoutCtrl *ctrl) {
    entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x1E, 1, 0.1f);
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_w41_b_set_band_step_handler(ctrl, map_sentry_strafe_fire_step, map_sentry_strafe_fire_step, ctrl->on_attack, NULL, map_w31_j_sentry_action);
}
