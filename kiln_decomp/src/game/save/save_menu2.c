/* Scripted camera anchor application opcode handler. */
#include "common.h"
#include "save/save_menu.h"

void script_op_apply_camera_anchor(ScriptMenuCmd *cmd) {
    save_camera_anchor.active_flag = save_camera_anchor_backup.active_flag;
    save_camera_anchor.mode_flag = save_camera_anchor_backup.mode_flag;
    Vector_Copy(save_camera_anchor.vec0, save_camera_anchor_backup.vec0);
    Vector_Copy(save_camera_anchor.vec1, save_camera_anchor_backup.vec1);
    game_work_state.cam_anchor_flag_a = 1;
    game_work_state.cam_anchor_flag_b = 1;
    cmd->active = 0;
}
