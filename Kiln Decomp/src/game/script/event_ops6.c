#include <stdint.h>
#include "script/event_ops.h"

void script_op_fade_color_lerp(ScriptOpContext *cmd) {
    game_work_state.pad215[7] = 1;
    cmd->step += 1;
    game_work_state.pad215[8] = (cmd->slots[0].value.as_s32 * cmd->step) / cmd->slots[2].value.as_s32;
    game_work_state.pad215[9] = (cmd->slots[1].value.as_s32 * cmd->step) / cmd->slots[2].value.as_s32;
    if (cmd->step >= cmd->slots[2].value.as_s32) {
        cmd->active = 0;
    }
}

void script_op_set_camera_params(ScriptOpContext *cmd) {
    core_switch_stage_tex_bank(cmd->slots[0].value.as_s32);
    cmd->active = 0;
    game_camera[0] = cmd->slots[1].value.as_f32;
    game_camera[1] = cmd->slots[2].value.as_f32;
    game_camera[2] = cmd->slots[3].value.as_f32;
    game_camera[4] = cmd->slots[4].value.as_f32;
    game_camera[5] = cmd->slots[5].value.as_f32;
}

void script_op_wait_input_mask(ScriptOpContext *cmd) {
    if ((pad_buttons_held.raw & cmd->slots[0].value.as_s32) != 0) {
        cmd->active = 0;
    }
}

void script_op_set_entity_sub_flag(ScriptOpContext *cmd) {
    ScriptEntity *entity = (ScriptEntity *)(uintptr_t)script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    s32 sub_idx = gfx_find_anim_part_index((s32)(uintptr_t)entity, cmd->slots[2].value.as_s32);

    if ((entity->flags & 0x8000) == 0) {
        entity->sub_arr[sub_idx].sub_flag = cmd->slots[3].value.as_u8;
        cmd->active = 0;
    }
    entity->sub_arr[sub_idx].sub_flag = cmd->slots[3].value.as_u8;
    cmd->active = 0;
}

void script_op_move_entity_to(ScriptOpContext *cmd) {
    s32 entity = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    if (gfx_blend_pose_to_anim_slot(entity, cmd->slots[2].value.as_u8, cmd->slots[3].value.as_f32) == 1) {
        cmd->active = 0;
    }
}
