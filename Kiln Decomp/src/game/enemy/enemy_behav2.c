/* Enemy hit reaction and orbit/strafe helpers (0x00147D88 - 0x00147F77). */
#include "common.h"
#include "core/game.h"
#include "enemy/enemy_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_play_sfx(void *ctrl, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume);
extern s32 entity_play_sfx_1c6(void *ctrl);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 effect_burst_run(void *ctrl, void *target);

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_act_e_deactivate(void *ctrl);
extern s32 map_w39_g_idle_step(EnemyBehavCtrl *ctrl, void *actor);

void enemy_behav_step_sub(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    entity_act_c_step_ctrl(ctrl, target);
}

void enemy_behav_recover_push(EnemyBehavCtrl *ctrl) {
    ctrl->flags &= ~8;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w39_g_idle_step);
    }
}

void enemy_behav_hit_react(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->flags &= ~8;
        entity_play_sfx(ctrl, 0xBD2, 0x7F, 0, 2500.0f);
        ctrl->step_state += 1;
    }
    if (entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
        if (entity_motion_op_ba30(target, 2) != 0) {
            entity_act_e_deactivate(ctrl);
        } else if (target->model->bones[0].state_id == (s32)enemy_hit_react_sfx_state_id) {
            entity_play_sfx_1c6(ctrl);
        }
    }
}

void enemy_behav_burst_die(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    effect_burst_run(ctrl, target);
}

s32 enemy_check_strafe_input(EnemyBehavCtrl *ctrl) {
    f32 dir;

    if (!(pad_buttons_held.raw & 0x20)) {
        dir = (pad_buttons_held.raw & 0x80) ? -1.0f : 0.0f;
    } else {
        dir = 1.0f;
    }
    return (ctrl->turn_dir * dir) > 0.0f;
}

void enemy_set_orbit_dir(EnemyBehavCtrl *ctrl, f32 dir) {
    ctrl->move_mode = 0;
    ctrl->move_timer = 0;
    ctrl->turn_dir = dir;
    if (dir == 1.0f) {
        ctrl->phase_a = 0xC;
        ctrl->phase_b = 0xD;
    } else if (dir == -1.0f) {
        ctrl->phase_a = 0xE;
        ctrl->phase_b = 0xF;
    } else {
        ctrl->phase_a = 1;
        ctrl->phase_b = 0xD;
    }
}
