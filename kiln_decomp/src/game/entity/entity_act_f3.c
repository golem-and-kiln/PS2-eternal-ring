/* Wing-boss jump launch, hit hooks, retreat, jump arc, and wing setup (0x00133648 - 0x00133A5F). */
#include "common.h"
#include "entity/entity_act_f.h"

void entity_act_f_launch_jump(EntityActFCtrl *ctrl) {
    f32 gravity;
    f32 init_vel_y;
    f32 flight_frames;

    gravity = -entity_act_f_jump_gravity;
    init_vel_y = wing_boss_jump_vel_y_step;
    ctrl->vel_y_step = init_vel_y;
    ctrl->velocity[1] = gravity;
    flight_frames = (f32)(entity_w48_a_calc_jump_frames(ctrl->actor->pos[1], ctrl->max_rise, gravity, init_vel_y) + 2);
    ctrl->velocity[0] = (ctrl->target_pos[0] - ctrl->actor->pos[0]) / flight_frames;
    ctrl->velocity[2] = (ctrl->target_pos[2] - ctrl->actor->pos[2]) / flight_frames;
}

void entity_act_f_on_hit_a(EntityActFCtrl *ctrl, EntityActFActor *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
}

void entity_act_f_on_hit_bc(EntityActFCtrl *ctrl) {
    ctrl->motion_rate = 1.0f;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        ctrl->motion_rate = 0.2f;
        entity_w41_b_set_band_step_handler(ctrl, entity_w42_h_select_band_action, entity_w42_h_select_band_action, entity_act_f_strafe_circle, entity_act_f_idle_turn, entity_w42_h_select_band_action);
    }
}

void entity_act_f_retreat(EntityActFCtrl *ctrl, EntityActFActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_motion_op_b540(actor, 0, 1);
        ctrl->step_state++;
        break;
    case 1:
        if (entity_motion_op_ba30(actor, 0) != 0) {
            s32 duration;

            entity_motion_op_b6b0(ctrl, 1, 1, 0.3f);
            duration = (rand() % 0x1E) + 0xA;
            ctrl->work_30 = -3.0f;
            ctrl->step_state++;
            ctrl->state_timer = duration;
        }
        break;
    case 2:
        if (--ctrl->state_timer > 0) {
            entity_actor_move_forward(actor, ctrl->work_30);
        } else {
            entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
        }
        break;
    }
}

s32 entity_act_f_jump_arc(EntityActFCtrl *ctrl, EntityActFActor *actor, EntityActFAttackParam *param) {
    f32 start_pos[4];

    ctrl->reset_flag = 0;
    switch (ctrl->step_state) {
    case 0:
        ctrl->work_30 = actor->pos[0];
        ctrl->work_34 = actor->pos[1];
        ctrl->work_38 = actor->pos[2];
        Vector_Copy(ctrl->velocity, param->offset);
        ctrl->vel_y_step = param->vel_y;
        ctrl->step_state++;
        /* fallthrough */
    case 1:
        entity_motion_op_b890(ctrl, param->anim_rise, ctrl->step_timer, 0xA, 0, 0.2f);
        ctrl->velocity[1] += ctrl->vel_y_step;
        actor->pos[1] += ctrl->velocity[1];
        ctrl->rise_accum += ctrl->velocity[1];
        entity_actor_move_strafe(actor, ctrl->velocity[0], ctrl->velocity[2]);
        if (ctrl->max_rise <= actor->pos[1]) {
            actor->pos[1] = ctrl->max_rise;
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 2:
        if (entity_motion_op_b890(ctrl, param->anim_end, ctrl->step_timer, 0xA, 0, 0.2f) != 0) {
            start_pos[0] = ctrl->work_30;
            start_pos[1] = ctrl->work_34;
            start_pos[2] = ctrl->work_38;
            start_pos[3] = 0.0f;
            param->dist = Vec_DistanceXZ(start_pos, actor->pos);
            return 1;
        }
        break;
    }
    return 0;
}

void entity_act_f_init_wings(EntityActFCtrl *ctrl) {
    ctrl->actor->bones[0x14].hidden = 1;
    ctrl->actor->bones[0x15].hidden = 1;
    ctrl->actor->bones[0x17].hidden = 1;
    ctrl->actor->bones[0x16].hidden = 1;
    ctrl->on_alt = effect_free_voice_cb;
    ctrl->on_damage = entity_w44_e_death_fall;
    ctrl->flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, entity_wing_fly_update);
}
