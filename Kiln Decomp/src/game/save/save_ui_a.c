/* Scripted camera look-at position opcode handler. */
#include "common.h"
#include "save/save_ui_a.h"

void save_ui_a_camera_look_at_pos(SaveUiACmd *cmd) {
    if ((cmd->state_flags & 1) ||
        !save_init_camera_aim(
            cmd,
            cmd->slots[0].value.as_f32 - game_camera[0],
            cmd->slots[1].value.as_f32 - game_camera[1],
            cmd->slots[2].value.as_f32 - game_camera[2])) {
        save_step_camera_aim(cmd);
    }
}
