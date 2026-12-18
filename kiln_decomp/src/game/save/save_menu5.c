/* Scripted controller rumble event opcode handler. */
#include "common.h"
#include "save/save_menu.h"

void script_op_set_rumble(ScriptMenuCmd *cmd) {
    if (cmd->slots[1].value.as_s32 >= 0x20) {
        cmd->slots[1].value.as_s32 = 0x20;
    }
    cmd->active = 0;
    player_render_work.rumble_power = cmd->slots[0].value.as_u16;
    player_render_work.rumble_timer = cmd->slots[1].value.as_u16;
}
