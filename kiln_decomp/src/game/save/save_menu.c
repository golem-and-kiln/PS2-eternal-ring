/* Scripted fog range event opcode handlers. */
#include "common.h"
#include "save/save_menu.h"

void script_op_set_fog_range(ScriptMenuCmd *cmd) {
    SaveMenuDisplayFog *fog = &stage_control->fog;

    cmd->active = 0;
    fog->fog_near = cmd->slots[0].value.as_f32;
    fog->fog_far = cmd->slots[1].value.as_f32;
}

void script_op_reset_fog_range(ScriptMenuCmd *cmd) {
    Vector_Copy(stage_control->fog.fog_vec, stage_default_fog_vec);
    cmd->active = 0;
}
