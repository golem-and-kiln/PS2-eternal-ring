/* Map stalker creature AI state machine and phase/swim reset helpers. */
#include <stdint.h>
#include "common.h"
#include "map/map_ops.h"
#include "effect/effect_ops.h"

extern s32 entity_motion_op_ba30(MapEntityActor *actor, s32 anim_id);
extern void entity_act_c_step_ctrl_masked(MapEntityCtrl *ctrl, s32 slot);
extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 flags);
// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(MapEntityCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(MapEntityCtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(MapEntityCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(MapEntityCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(MapEntityCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapEntityCtrl *ctrl, void *branch_a, void *branch_b, void *branch_c, void *branch_d, void *branch_e);
extern s32 entity_act_d_rand_percent(void);
extern void entity_act_e_deactivate(MapEntityCtrl *ctrl);
extern s32 map_w49_d_stalker_swim_step(MapEntityCtrl *ctrl, MapEntityActor *actor, s32 sync_sub);

void map_stalker_action_init(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    if (ctrl->step_state == 0) {
        map_stalker_set_phase(ctrl, 0);
        entity_play_actor_anim(actor, 0, 0, 0);
        entity_play_actor_anim(actor, 1, 0, 0);
        ctrl->step_state += 1;
    }
    entity_w41_b_set_band_step_handler(ctrl, map_stalker_action_emerge, map_stalker_action_emerge, map_stalker_action_emerge, map_stalker_action_emerge, NULL);
}

void map_stalker_action_emerge(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    f32 speed;

    if (ctrl->step_state == 0) {
        map_stalker_set_phase(ctrl, 0);
        ctrl->mode.flags &= ~((u64)1 << 50);
        entity_play_sfx_channel_default(ctrl, 5);
        ctrl->step_state += 1;
    }
    speed = 0.4f;
    entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 4, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 4, speed, 0) != 0) {
        if (entity_act_c_is_anim_finished(actor, 1, 8) != 0) {
            map_stalker_set_phase(ctrl, 1);
            ctrl->mode.flags |= ((u64)1 << 50);
            entity_w41_b_set_band_step_handler(ctrl, map_stalker_action_chase, map_stalker_action_wait, map_stalker_action_wait, map_stalker_action_wait, map_stalker_action_submerge);
        }
    }
}

void map_stalker_action_chase(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    if (ctrl->step_state == 0) {
        map_stalker_reset_swim(ctrl);
        ctrl->hit_flag_a = 0;
        ctrl->hit_flag_b = 0;
        ctrl->mode.wait.wait_limit = entity_rand_range(0x1E, 0x78);
        ctrl->step_state += 1;
    }
    if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0x14, 0.15f, 0) != 0) {
        if (actor->model->bones[3].state_id == 0x13) {
            entity_play_sfx_channel_default(ctrl, 2);
        }
        if ((ctrl->hit_flag_a == 0) && (entity_try_apply_in_bone_state_range(ctrl, 0, 0x14, 0x1C) != 0)) {
            ctrl->hit_flag_a = 1;
        }
    } else {
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
    }
    if (ctrl->hit_flag_b == 0) {
        ctrl->hit_flag_b = map_w49_d_stalker_swim_step(ctrl, actor, 0);
    }
    if (entity_act_c_is_anim_finished(actor, 1, 9) != 0) {
        ctrl->mode.wait.wait_limit -= 1;
        if (ctrl->mode.wait.wait_limit < 0) {
            if (ctrl->hit_flag_b != 0) {
                entity_w41_b_set_band_step_handler(ctrl, map_stalker_action_chase, map_stalker_action_wait, map_stalker_action_wait, map_stalker_action_wait, map_stalker_action_submerge);
            }
        }
    }
}

void map_stalker_action_wait(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        map_stalker_reset_swim(ctrl);
        ctrl->step_state += 1;
        break;
    case 1:
        if (map_w49_d_stalker_swim_step(ctrl, actor, 1) != 0) {
            ctrl->step_timer = 0;
            ctrl->mode.wait.wait_limit = entity_rand_range(2, 0x1E);
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (ctrl->step_timer >= ctrl->mode.wait.wait_limit) {
            if (entity_w41_b_set_band_step_handler(ctrl, map_stalker_action_chase, NULL, NULL, NULL, map_stalker_action_submerge) == 0) {
                ctrl->step_state = 1;
            }
        }
        break;
    }
}

void map_stalker_cleanup(MapEntityCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void map_stalker_on_hit(MapEntityCtrl *ctrl) {
    s32 limit;

    if (ctrl->step_state == 0) {
        if (map_stalker_get_phase(ctrl) == 0) {
            entity_w31_d_call_step_handler(ctrl, map_stalker_action_emerge);
            return;
        }
        limit = (s32)(ctrl->hit_mode != 0 ? map_stalker_hit_submerge_chance : map_stalker_submerge_chance_normal);
        if (entity_act_d_rand_percent() < limit) {
            entity_w31_d_call_step_handler(ctrl, map_stalker_action_submerge);
            return;
        }
    }
    if (effect_push_and_step_motion((EffectController *)ctrl, 3, 3) != 0) {
        entity_w41_b_set_band_step_handler(ctrl, map_stalker_action_chase, map_stalker_action_wait, map_stalker_action_wait, map_stalker_action_wait, map_stalker_action_wait);
    }
}

void map_stalker_on_die(MapEntityCtrl *ctrl, s32 param) {
    if (map_stalker_get_phase(ctrl) != 0) {
        effect_burst_run((EffectController *)ctrl, (void *)(intptr_t)param);
        return;
    }
    entity_act_e_deactivate(ctrl);
}

void map_stalker_action_submerge(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    f32 speed;

    if (ctrl->step_state == 0) {
        ctrl->mode.flags &= ~((u64)1 << 50);
        ctrl->submerge_timer = entity_rand_range(0x3C, 0xB4);
        ctrl->step_state += 1;
    }
    speed = 0.1f;
    entity_act_c_blend_or_play(ctrl, 1, 2, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 2, ctrl->step_timer, 0x14, speed, 0) != 0) {
        if (entity_motion_op_ba30((void *)actor, 2) != 0) {
            ctrl->submerge_timer -= 1;
            if (ctrl->submerge_timer < 0) {
                entity_w41_b_set_band_step_handler(ctrl, map_stalker_action_emerge, map_stalker_action_emerge, map_stalker_action_emerge, map_stalker_action_emerge, map_stalker_action_init);
            }
            map_stalker_set_phase(ctrl, 0);
            ctrl->mode.flags |= ((u64)1 << 50);
        }
    }
}

void map_stalker_set_phase(MapEntityCtrl *ctrl, s8 phase) {
    ctrl->phase = phase;
}

s8 map_stalker_get_phase(MapEntityCtrl *ctrl) {
    return ctrl->phase;
}

void map_stalker_reset_swim(MapEntityCtrl *ctrl) {
    ctrl->swim_step = 0;
    ctrl->swim_timer = 0;
}
