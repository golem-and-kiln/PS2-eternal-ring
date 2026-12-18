/* Model sentinel dash launch and bipedal creature initialization and patrol states (0x00138860 - 0x00138BE0). */
#include "common.h"
#include "model/model_w41_d.h"

extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelW41DCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void entity_set_part_flag(ModelW41DActor *actor, s32 index, s8 flag);
extern s32 entity_w31_d_queue_step_handler(ModelW41DCtrl *ctrl, void *handler);
extern void model_sentinel_dash_step(ModelW41DCtrl *ctrl, ModelW41DActor *target);
// match: caller uses s32 return without module-private ModelW43HStepFn typedef
extern s32 model_w43_h_queue_band_step_handler(ModelW41DCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void model_w28_f_walk_approach(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern void model_w28_f_turn_to_target(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern void model_w28_f_melee_attack(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern void model_w28_f_on_damage(ModelW41DCtrl *ctrl);
extern void model_w28_f_on_alert(ModelW41DCtrl *ctrl);
extern void model_w28_f_on_death(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern void model_w28_f_sub_watch_target(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern void model_w28_f_on_update(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern s32 model_w28_f_step_idle_anim(ModelW41DCtrl *ctrl, s32 timer);
extern void model_w28_f_reset_walk(ModelW41DCtrl *ctrl);
extern s32 model_w28_f_step_walk_cycle(ModelW41DCtrl *ctrl, ModelW41DActor *target);
extern s32 model_w32_a_get_target_band_and_aim(ModelW41DCtrl *ctrl);
extern void model_w32_a_set_sub_handler(ModelW41DCtrl *ctrl, void *sub_handler);

void model_w41_d_sentinel_start_dash(ModelW41DCtrl *ctrl, s32 band) {
    f32 raw_angle = entity_calc_xz_yaw(ctrl->actor->pos, ctrl->target_pos) + 6.2831854820251465f;

    ctrl->dash_count = band;
    raw_angle -= (f32)(s32)(raw_angle / 6.2831854820251465f) * 6.2831854820251465f;
    ctrl->target_yaw = raw_angle - 3.1415927410125732f;
    entity_w31_d_queue_step_handler(ctrl, model_sentinel_dash_step);
}

void model_w41_d_init_biped(ModelW41DCtrl *ctrl) {
    ctrl->stance_flag = 1;
    ctrl->active_flag = 0;
    ctrl->aim_head_flag = 0;
    ctrl->aim_sub_flag = 0;
    ctrl->aggro_flag = 0;
    ctrl->on_damage_a = model_w28_f_on_damage;
    ctrl->on_damage_b = model_w28_f_on_damage;
    ctrl->on_alert = model_w28_f_on_alert;
    ctrl->on_update = model_w28_f_on_update;
    ctrl->on_death = model_w28_f_on_death;
    entity_set_part_flag(ctrl->actor, 0x11, 2);
    entity_set_part_flag(ctrl->actor, 0x10, 2);
    entity_set_part_flag(ctrl->actor, 0x12, 2);
    ctrl->actor->skeleton->jaw_aim_flag = 1;
    entity_w31_d_queue_step_handler(ctrl, model_w41_d_idle_or_approach);
    model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_watch_target);
}

void model_w41_d_idle_or_approach(ModelW41DCtrl *ctrl) {
    if (model_w43_h_queue_band_step_handler(ctrl, model_w28_f_melee_attack, model_w28_f_walk_approach, model_w28_f_walk_approach, model_w28_f_walk_approach, NULL) == 0) {
        entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    }
}

void model_w41_d_patrol(ModelW41DCtrl *ctrl, ModelW41DActor *target) {
    ctrl->active_flag = 1;
    ctrl->patrol_timer -= 1;
    switch (ctrl->step_state) {
    case 0:
        if (model_w28_f_step_idle_anim(ctrl, ctrl->step_timer) != 0) {
            ctrl->patrol_timer = entity_rand_range(0x4B0, 0x708);
            ctrl->step_state = 1;
        }
        break;
    case 1:
        ctrl->segment_timer = entity_rand_range(0x1E, 0x78);
        ctrl->step_state = 2;
        /* fall through */
    case 2:
        ctrl->segment_timer -= 1;
        switch (model_w32_a_get_target_band_and_aim(ctrl)) {
        case 0:
            entity_w31_d_queue_step_handler(ctrl, model_w28_f_melee_attack);
            break;
        case 1:
            if (ctrl->step_timer < 0x79) {
                ctrl->step_state = 3;
            } else {
                entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);
            }
            break;
        case 2:
            if (ctrl->patrol_timer < 0) {
                entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);
            } else if (ctrl->segment_timer < 0) {
                ctrl->step_state = 3;
            }
            break;
        case 3:
            ctrl->step_state = 3;
            break;
        case 4:
            entity_w31_d_queue_step_handler(ctrl, model_w41_d_idle_or_approach);
            break;
        }
        break;
    case 3:
        if (ctrl->aggro_flag != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);
            return;
        }
        model_w28_f_reset_walk(ctrl);
        ctrl->step_state = 4;
        /* fall through */
    case 4:
        if (model_w28_f_step_walk_cycle(ctrl, target) != 0) {
            ctrl->step_state = 1;
        }
        break;
    }
}
