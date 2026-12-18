#include "script/event_ops.h"

void script_op_stop_effect(ScriptOpContext *cmd) {
    Sound_StopStream();
    cmd->active = 0;
}

s32 script_get_target_entity(s32 kind, s32 index) {
    switch (kind) {
        case 0:
            return stage_model_slots + index * 0x180;
        case 1:
            return stage_prop_model_slots + index * 0x180;
        case 2:
            return stage_actor_model_slots + index * 0x180;
        case 3:
            return script_extra_model_slots + index * 0x180;
        case -1:
            return current_script_vm->target;
    }
    return 0;
}
