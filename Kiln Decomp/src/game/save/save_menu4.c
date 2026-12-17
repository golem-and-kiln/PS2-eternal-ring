/* Scripted event trigger and dialog start opcode handlers. */
#include "common.h"
#include "save/save_menu.h"

void script_op_trigger_event_12a8c8(ScriptMenuCmd *cmd) {
    entity_add_inventory_count(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    cmd->active = 0;
}

void script_op_trigger_event_121720(ScriptMenuCmd *cmd) {
    core_sync_player_stage_ground();
    cmd->active = 0;
}

void script_op_start_dialog(ScriptMenuCmd *cmd) {
    if (player_combat_flag[0] == 0 && game_work_state.dialog_active == 0) {
        item_act_f_close_quick_item_bar();
        game_work_state.dialog_active = 1;
        game_work_state.dialog_trigger = 1;
        game_work_state.dialog_id = cmd->slots[0].value.as_u16;
    }
    cmd->active = 0;
}
