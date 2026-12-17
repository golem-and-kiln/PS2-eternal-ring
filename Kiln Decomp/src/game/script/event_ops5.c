#include "script/event_ops.h"

void script_op_wait_entity_done(ScriptOpContext *cmd) {
    s32 entity = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    gfx_update_model_anim(entity);
    if (tex_ops_c_is_anim_finished(entity) != 0) {
        cmd->active = 0;
    }
}

void script_op_enable_flag(ScriptOpContext *cmd) {
    script_cam_rot_lock[0] = 1;
    cmd->active = 0;
}

void script_op_disable_flag(ScriptOpContext *cmd) {
    script_cam_rot_lock[0] = 0;
    cmd->active = 0;
}
