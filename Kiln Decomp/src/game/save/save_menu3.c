/* Scripted actor motion event opcode handler. */
#include "common.h"
#include "save/save_menu.h"

void script_op_set_actor_motion(ScriptMenuCmd *cmd) {
    core_advance_clock_to_time(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32, 0);
    cmd->active = 0;
}
