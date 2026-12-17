#include "script/event_ops.h"

void script_op_set_pair(ScriptOpContext *cmd) {
    Sound_StopOrFadeSeSlot(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    cmd->active = 0;
}

void script_op_set_packed_pair(ScriptOpContext *cmd) {
    sound_ops_a_play_se_simple(cmd->slots[0].value.as_s32, (cmd->slots[2].value.as_s32 << 16) | cmd->slots[1].value.as_s32);
    cmd->active = 0;
}

void script_op_get_packed_pair(ScriptOpContext *cmd) {
    s32 result = sound_ops_a_play_se_loop(cmd->slots[0].value.as_s32, (cmd->slots[2].value.as_s32 << 16) | cmd->slots[1].value.as_s32);
    save_w32_j_write_target_s32(&cmd->slots[2].target, result);
    cmd->active = 0;
}

void script_op_query_range_a(ScriptOpContext *cmd) {
    u8 stack_pad[0x10];
    s32 result = sound_play_se_3d_at(
        cmd->slots[0].value.as_s32,
        cmd->slots[1].value.as_s32,
        cmd->slots[2].value.as_s32,
        cmd->slots[3].value.as_f32,
        cmd->slots[4].value.as_f32,
        cmd->slots[5].value.as_f32,
        cmd->slots[6].value.as_f32);
    (void)stack_pad;
    save_w32_j_write_target_s32(&cmd->slots[6].target, result);
    cmd->active = 0;
}

void script_op_query_range_b(ScriptOpContext *cmd) {
    u8 stack_pad[0x10];
    s32 result = sound_play_se_3d_loop_at(
        cmd->slots[0].value.as_s32,
        cmd->slots[1].value.as_s32,
        cmd->slots[2].value.as_s32,
        cmd->slots[3].value.as_f32,
        cmd->slots[4].value.as_f32,
        cmd->slots[5].value.as_f32,
        cmd->slots[6].value.as_f32);
    (void)stack_pad;
    save_w32_j_write_target_s32(&cmd->slots[6].target, result);
    cmd->active = 0;
}

void script_op_clear_flags(ScriptOpContext *cmd) {
    Sound_FadeOutAndStopAll();
    cmd->active = 0;
}

void script_op_set_range_params(ScriptOpContext *cmd) {
    sound_ops_a_set_se_pos(
        cmd->slots[0].value.as_s32,
        cmd->slots[1].value.as_f32,
        cmd->slots[2].value.as_f32,
        cmd->slots[3].value.as_f32,
        cmd->slots[4].value.as_f32);
    cmd->active = 0;
}

void script_op_trigger_action_a(ScriptOpContext *cmd) {
    item_start_bgm_playback();
    cmd->active = 0;
}

void script_op_trigger_action_b(ScriptOpContext *cmd) {
    Sound_BeginBgmFadeOut();
    cmd->active = 0;
}
