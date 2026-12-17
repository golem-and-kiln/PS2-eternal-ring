/* Guard shield-throw behavior and script VM, audio stream, and entity step opcodes. */
#include "common.h"
#include "script/script_runtime.h"
#include <math.h>

void script_behav_guard_throw_shield(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    f32 prev_target_pos[4];
    f32 target_delta[4];
    f32 predicted_pos[4];
    f32 dir_vec[4];
    f32 delta_vec[4];
    f32 target_yaw;
    f32 delta_yaw;
    f64 abs_delta;
    f32 dir_len;
    f32 delta_len;
    f32 speed_ratio;
    f32 dot_product;
    u16 shield_state;

    switch (ctrl->step_state) {
        case 0:
            entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
            ctrl->step_timer = 0;
            ctrl->step_state = 1;
            break;
        case 1:
            ctrl->saved_pos_x = ctrl->target_pos[0];
            ctrl->saved_pos_z = ctrl->target_pos[2];
            if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.15f) != 0) {
                shield_state = actor->model->bones[16].state_id;
                if (shield_state == 0x11) {
                    entity_play_sfx_channel(ctrl, 3, script_guard_alert_radius);
                }
                if (actor->model->bones[16].state_id < 0x55) {
                    entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, script_behav_guard_patrol, NULL, NULL, NULL);
                    return;
                }
                script_behav_set_shield_flag(ctrl, 1);
            }
            if (entity_motion_op_ba30(actor, 9) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state = 2;
            }
            break;
        case 2:
            prev_target_pos[0] = ctrl->saved_pos_x;
            prev_target_pos[1] = ctrl->target_pos[1];
            prev_target_pos[2] = ctrl->saved_pos_z;
            prev_target_pos[3] = 0.0f;
            Vector_Subtract(target_delta, ctrl->target_pos, prev_target_pos);
            ctrl->saved_pos_x = (f32)(s32)ctrl->target_pos[0];
            ctrl->saved_pos_z = (f32)(s32)ctrl->target_pos[2];
            ctrl->dir_x = target_delta[0];
            ctrl->alt.dir_z = target_delta[2];
            Vector_Scale(target_delta, target_delta, ctrl->move_speed);
            Vector_Add(predicted_pos, ctrl->target_pos, target_delta);

            target_yaw = entity_calc_xz_yaw(actor->pos, predicted_pos) + 6.2831854820251465f;
            target_yaw -= (f32)(s32)(target_yaw / 6.2831854820251465f) * 6.2831854820251465f;
            target_yaw -= 3.1415927410125732f;
            while (3.1415927410125732f < target_yaw) {
                target_yaw -= 6.2831854820251465f;
            }
            while (target_yaw < -3.1415927410125732f) {
                target_yaw += 6.2831854820251465f;
            }

            ctrl->prev_dist = actor->rot[1];
            ctrl->timer_10 = 0x28;
            delta_yaw = entity_act_h_wrap_angle_diff(target_yaw, actor->rot[1]);
            ctrl->step_timer = 0;
            ctrl->delta_yaw = delta_yaw;
            abs_delta = (f64)delta_yaw;
            if (abs_delta < 0.0) {
                abs_delta = -abs_delta;
            }
            if (abs_delta > 0.2617993950843811) {
                ctrl->step_state = 3;
                entity_motion_op_b540(actor, 0xA, 0);
                return;
            }
            actor->rot[1] = target_yaw;
            ctrl->step_state = 4;
            break;
        case 3:
            if (entity_lerp_actor_yaw(ctrl, ctrl->prev_dist, ctrl->delta_yaw, ctrl->step_timer, ctrl->timer_10) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state = 4;
            }
            break;
        case 4:
            if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 0xA, 0, 0.25f) != 0) {
                if (actor->model->bones[16].state_id < 0x16) {
                    return;
                }
                script_behav_drop_shield(ctrl, 0.0f);
                ctrl->step_timer = 0;
                ctrl->step_state = 5;
            }
            break;
        case 5:
            if (ctrl->step_timer < 0x3D) {
                return;
            }
            dir_vec[0] = ctrl->dir_x;
            dir_vec[1] = 0.0f;
            dir_vec[2] = ctrl->alt.dir_z;
            dir_vec[3] = 0.0f;
            dir_len = sqrtf(dir_vec[0] * dir_vec[0] + dir_vec[2] * dir_vec[2]);

            delta_vec[0] = ctrl->target_pos[0] - ctrl->saved_pos_x;
            delta_vec[1] = 0.0f;
            delta_vec[2] = ctrl->target_pos[2] - ctrl->saved_pos_z;
            delta_vec[3] = 0.0f;
            delta_len = sqrtf(delta_vec[0] * delta_vec[0] + delta_vec[2] * delta_vec[2]);

            if (1.0f < dir_len) {
                speed_ratio = delta_len / dir_len;
                dot_product = dir_vec[0] * delta_vec[0] + dir_vec[1] * delta_vec[1] + dir_vec[2] * delta_vec[2];
                ctrl->move_speed = (dot_product < 0.0f) ? -speed_ratio : speed_ratio;
            } else {
                ctrl->move_speed = 1.0f;
            }
            entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
            break;
    }
}

void script_op_wait_external_idle(ScriptOpContext *cmd) {
    if (script_external_state.busy == 0) {
        if (script_external_state.state == 0 || script_external_state.state == 3) {
            cmd->active = 0;
        }
    }
}

void script_op_reset_all_vms(ScriptOpContext *cmd) {
    ScriptVmRuntime *vm_list = (ScriptVmRuntime *)script_vm_contexts;
    s32 i;
    s32 j;

    for (i = 0; i < 24; i++) {
        vm_list[i].active = 0;
        for (j = 15; j >= 0; j--) {
            vm_list[i].slots[j].active = 0;
        }
    }
    cmd->active = 0;
}

void script_op_load_bgm_by_id(ScriptOpContext *cmd) {
    u8 *arena_buf = memory_arena->primary_base;

    switch (cmd->handle) {
        case 0:
            item_reset_bgm_driver();
            cmd->handle += 1;
            break;
        case 1:
            save_cd_read_entry(cmd->slots[0].value.as_s32 + 0x708, arena_buf, 1, 0);
            cmd->handle += 1;
            break;
        case 2:
            if (cd_archive_state.last_completed == 0) {
                return;
            }
            cmd->handle += 1;
            break;
        case 3:
            Sound_QueueBgmPack(cmd->slots[0].value.as_s32, arena_buf);
            cmd->handle += 1;
            break;
        case 4:
            if (sound_w41_i_step_load_bgm_pack() != 0) {
                cmd->active = 0;
            }
            break;
    }
}

void script_op_load_stage_bgm(ScriptOpContext *cmd) {
    ScriptMemoryArenaView *arena_view = (ScriptMemoryArenaView *)memory_arena;
    u8 *arena_buf = arena_view->primary_base;
    u8 bgm_id = arena_view->stage_header->bgm_id;

    switch (cmd->handle) {
        case 0:
            if (cd_archive_state.active_entry != 0) {
                return;
            }
            item_reset_bgm_driver();
            cmd->handle += 1;
            break;
        case 1:
            save_cd_read_entry(bgm_id + 0x708, arena_buf, 1, 0);
            cmd->handle += 1;
            break;
        case 2:
            if (cd_archive_state.last_completed == 0) {
                return;
            }
            cmd->handle += 1;
            break;
        case 3:
            Sound_QueueBgmPack(bgm_id, arena_buf);
            cmd->handle += 1;
            break;
        case 4:
            if (sound_w41_i_step_load_bgm_pack() != 0) {
                cmd->active = 0;
            }
            break;
    }
}

void script_op_play_bgm_stream(ScriptOpContext *cmd) {
    if (cmd->step == 0) {
        Sound_StartStreamSlot(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
        cmd->step = 1;
    }
    if (sound_ops_a_remote_stream_cmd() != 0) {
        Sound_ResumeStream();
        cmd->active = 0;
    }
}

void script_sync_var_table_ptrs(void) {
    script_var_table_ptrs[1] = stage_model_slots;
    script_var_table_ptrs[4] = script_extra_model_slots;
    script_var_table_ptrs[2] = stage_prop_model_slots;
    script_var_table_ptrs[3] = stage_actor_model_slots;
}

void script_op_step_entity_anim(ScriptOpContext *cmd) {
    s32 entity = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);

    gfx_update_model_anim(entity);
    cmd->slots[2].value.as_s32 -= 1;
    if (cmd->slots[2].value.as_s32 <= 0) {
        cmd->active = 0;
    }
}
