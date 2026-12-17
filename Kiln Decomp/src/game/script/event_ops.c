#include "script/event_ops.h"

void script_op_nop(ScriptOpContext *cmd) {
    (void)cmd;
}

void script_op_wait(ScriptOpContext *cmd) {
    cmd->slots[0].value.as_s32 -= 1;
    if (cmd->slots[0].value.as_s32 <= 0) {
        cmd->active = 0;
    }
}

void script_op_run_async_task(ScriptOpContext *cmd) {
    if (cmd->step == 0) {
        cmd->step = 1;
        cmd->handle = libdev_spawn_script_vm(cmd->slots[0].value.as_s32, 0);
        if (cmd->slots[1].value.as_s32 == 1) {
            cmd->active = 0;
        }
    } else if (script_vm_is_active(cmd->handle) == 0) {
        cmd->active = 0;
    }
}

void script_op_reset_state(ScriptOpContext *cmd) {
    script_external_state.state = 0;
    script_external_state.busy = 0;
    item_hud_reset_overlays();
    cmd->active = 0;
}
