#include "script/event_ops.h"

void script_op_stop(ScriptOpContext *cmd) {
    cmd->active = 0;
}

void script_op_set_entity_state(ScriptOpContext *cmd) {
    s32 entity = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    tex_ops_a_select_anim_slot(entity, cmd->slots[2].value.as_s32);
    cmd->active = 0;
}
