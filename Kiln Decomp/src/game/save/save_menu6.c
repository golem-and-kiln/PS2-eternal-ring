/* Scripted SE stop, camera offset clear, and no-op stub opcode handlers. */
#include "common.h"
#include "save/save_menu.h"

void script_op_stop_actor_se(ScriptMenuCmd *cmd) {
    SaveMenuActorSlot *slot = &active_actor_slots[cmd->slots[0].value.as_s32];

    if (slot->se_slot < 0x50U) {
        Sound_StopOrFadeSeSlot(slot->se_slot, 1);
        slot->se_slot = 0x50U;
    }
    cmd->active = 0;
}

void script_op_clear_camera_offset(ScriptMenuCmd *cmd) {
    player_render_work.cam_offset[0] = 0;
    player_render_work.cam_offset[1] = 0;
    player_render_work.cam_offset[2] = 0;
    player_render_work.cam_offset[3] = 0;
    cmd->active = 0;
}

void script_op_noop_stub(ScriptMenuCmd *cmd) {
    cmd->active = 0;
}
