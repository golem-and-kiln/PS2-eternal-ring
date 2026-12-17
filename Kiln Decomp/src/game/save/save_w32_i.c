/* Scripted math and camera anchor opcodes. */
#include "common.h"
#include "save/save_w32_i.h"

void save_w32_i_clear_active(SaveW32ICmd *cmd) {
    cmd->active = 0;
}

void save_w32_i_eval_atan2(SaveW32ICmd *cmd) {
    save_w32_j_write_target_f32(&cmd->slots[1].target, atan2f(cmd->slots[0].value.as_f32, cmd->slots[1].value.as_f32));
    cmd->active = 0;
}

void save_w32_i_project_screen(SaveW32ICmd *cmd) {
    f32 world_pos[4];
    s32 screen_out[4];

    world_pos[0] = cmd->slots[0].value.as_f32;
    world_pos[1] = cmd->slots[1].value.as_f32;
    world_pos[2] = cmd->slots[2].value.as_f32;
    Vu0_SetModelMatrix(world_pos, screen_out);
    save_w32_j_write_target_s32(&cmd->slots[2].target, screen_out[0]);
    save_w32_j_write_target_s32(&cmd->slots[3].target, screen_out[1]);
    save_w32_j_write_target_s32(&cmd->slots[4].target, screen_out[2]);
    cmd->active = 0;
}

void save_w32_i_set_camera_anchor(SaveW32ICmd *cmd) {
    save_camera_anchor.active_flag = cmd->slots[0].value.as_s32;
    save_camera_anchor.mode_flag = cmd->slots[6].value.as_u8;
    save_camera_anchor.vec0[0] = cmd->slots[1].value.as_f32;
    save_camera_anchor.vec0[1] = cmd->slots[2].value.as_f32;
    save_camera_anchor.vec0[2] = cmd->slots[3].value.as_f32;
    save_camera_anchor.vec1[0] = cmd->slots[4].value.as_f32;
    save_camera_anchor.vec1[1] = cmd->slots[5].value.as_f32;
    game_work_state.cam_anchor_flag_a = 1;
    game_work_state.cam_anchor_flag_b = 1;
    cmd->active = 0;
}
