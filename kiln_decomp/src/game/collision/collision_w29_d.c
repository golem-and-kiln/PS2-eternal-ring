/* Boss entity collision and AI behavior helpers (0x0013C9A8 - 0x0013CE27). */
#include "common.h"
#include "collision/collision_w29_d.h"

typedef void (*CollisionW29DStateFn)(CollisionW29DCtrl *ctrl);

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Subtract(void *out, void *lhs, void *rhs);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 entity_act_c_blend_or_play(CollisionW29DCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_step_blend_and_play(CollisionW29DCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern void entity_act_c_step_ctrl_masked(CollisionW29DCtrl *ctrl, s32 channel_mask);
extern s32 entity_ctrl_get_target_band(CollisionW29DCtrl *ctrl);
extern s32 entity_play_sfx_1c4(CollisionW29DCtrl *ctrl);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void collision_w42_i_boss_strike(void *ctrl, void *actor);
extern void collision_boss_dash_step(CollisionW29DCtrl *ctrl);
extern void collision_boss_lunge_step(CollisionW29DCtrl *ctrl, CollisionW29DActor *actor);
extern void collision_w41_g_ease_bone_aim(CollisionW29DCtrl *ctrl, CollisionW29DActor *actor);
extern void collision_w31_f_set_track_flag(CollisionW29DCtrl *ctrl, s32 mode);
extern void script_behav_boss_alert(CollisionW29DCtrl *ctrl);
extern void script_behav_boss_idle(CollisionW29DCtrl *ctrl);

void collision_w29_d_boss_patrol(CollisionW29DCtrl *ctrl) {
    s32 elapsed;

    if (ctrl->step_state == 0) {
        collision_w31_f_set_track_flag(ctrl, 2);
        ctrl->state_timer = 0;
        ctrl->step_state += 1;
    }
    if (entity_w41_b_set_band_step_handler(ctrl, collision_w42_i_boss_strike, script_behav_boss_alert, script_behav_boss_alert, script_behav_boss_alert, NULL) != 0) {
        return;
    }
    entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0x78, 1, 0.1f);
    elapsed = ctrl->state_timer + 1;
    ctrl->state_timer = elapsed;
    if (elapsed >= 0x259) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_boss_idle);
    }
}

void collision_w29_d_boss_attack(CollisionW29DCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        entity_play_sfx_channel_default(ctrl, 3);
        ctrl->step_state += 1;
    }
    if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 0x14, 0.15f, 0) != 0) {
        ctrl->attack_active = 1;
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_attack_recover);
    }
    collision_w31_f_set_track_flag(ctrl, 2);
}

void collision_w29_d_boss_attack_recover(CollisionW29DCtrl *ctrl) {
    s32 elapsed;

    collision_w31_f_set_track_flag(ctrl, 2);
    if (ctrl->step_state == 0) {
        ctrl->state_timer = 0;
        ctrl->step_state += 1;
    }
    elapsed = ctrl->state_timer + 1;
    ctrl->state_timer = elapsed;
    if (elapsed >= 0xB) {
        ctrl->attack_active = 0;
        entity_w31_d_queue_step_handler(ctrl, script_behav_boss_alert);
    }
}

void collision_w29_d_update(CollisionW29DCtrl *ctrl, CollisionW29DActor *actor) {
    s8 mode;

    mode = ctrl->sub_mode;
    ctrl->sub_timer += 1;
    switch (mode) {
    case 0:
        collision_boss_dash_step(ctrl);
        break;
    case 1:
        collision_w29_d_sub_step_1(ctrl, actor);
        break;
    case 2:
        collision_boss_lunge_step(ctrl, actor);
        break;
    }
    collision_w41_g_ease_bone_aim(ctrl, actor);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

s32 collision_w29_d_on_sight(CollisionW29DCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == script_behav_boss_idle) {
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_patrol);
    }
    return 1;
}

void collision_w29_d_on_alert(CollisionW29DCtrl *ctrl) {
    CollisionW29DStateFn state_fn;

    state_fn = entity_w31_d_get_step_handler(ctrl);
    if (state_fn == collision_w29_d_boss_attack_recover) {
        entity_w31_d_queue_step_handler(ctrl, state_fn);
    } else if ((state_fn == script_behav_boss_alert) && (entity_ctrl_get_target_band(ctrl) >= 2)) {
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_attack);
    }
}

s32 collision_w29_d_check_guard(CollisionW29DCtrl *ctrl, CollisionW29DActor *actor, CollisionW29DHitSpan *hit_span) {
    f32 delta[4];
    CollisionW29DActor *owner;

    (void)actor;

    if (ctrl->attack_active == 0) {
        return 1;
    }
    Vector_Subtract(delta, hit_span->target_pos, hit_span->origin_pos);
    owner = ctrl->actor;
    if (((owner->forward[0] * delta[0]) + (owner->forward[1] * delta[1]) + (owner->forward[2] * delta[2])) < 0.0f) {
        return 1;
    }
    return 2;
}

void collision_w29_d_on_hit(CollisionW29DCtrl *ctrl, CollisionW29DActor *actor) {
    f32 saved_pos[4];
    f32 *actor_pos;

    actor_pos = actor->pos;
    ctrl->attack_active = 0;
    Vector_Copy(saved_pos, actor_pos);
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_patrol);
    }
    Vector_Copy(actor_pos, saved_pos);
}

void collision_w29_d_on_damage(CollisionW29DCtrl *ctrl) {
    ctrl->attack_active = 0;
    if (entity_w31_d_get_step_handler(ctrl) == script_behav_boss_idle) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_patrol);
    }
}
