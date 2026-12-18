/* Scripted effect spawn event opcode handler. */
#include "common.h"
#include "save/save_menu.h"
#include <string.h>

void script_op_spawn_effect(ScriptMenuCmd *cmd) {
    f32 pos[4];
    f32 rot[4];

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    pos[0] = cmd->slots[1].value.as_f32;
    pos[1] = cmd->slots[2].value.as_f32;
    pos[2] = cmd->slots[3].value.as_f32;
    rot[0] = cmd->slots[4].value.as_f32;
    rot[1] = cmd->slots[5].value.as_f32;
    rot[2] = cmd->slots[6].value.as_f32;
    effect_w29_b_spawn_spell(cmd->slots[0].value.as_s32, pos, rot, 0, cmd->slots[7].value.as_s32);
    cmd->active = 0;
}
