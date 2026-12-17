/* Scripted target entity yaw rotation opcode handler. */
#include <stdint.h>
#include "common.h"
#include "save/save_card_b.h"

void save_card_b_rotate_entity_yaw(SaveCardBCmd *cmd) {
    SaveCardBTargetEntity *entity =
        (SaveCardBTargetEntity *)(uintptr_t)script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    f32 prev_rem;
    f32 yaw;

    if (entity == NULL) {
        cmd->active = 0;
        return;
    }

    if (!(cmd->state_flags & 1)) {
        f32 target_rad;
        f32 delta_yaw;
        f32 step;

        cmd->slots[2].value.as_f32 = save_ui_a_deg_to_rad(cmd->slots[2].value.as_f32);
        cmd->slots[4].value.as_f32 = save_ui_a_deg_to_rad(cmd->slots[4].value.as_f32);
        target_rad = cmd->slots[2].value.as_f32;
        cmd->remaining_yaw = target_rad;
        cmd->target_yaw = target_rad;
        delta_yaw = target_rad - entity->yaw;
        cmd->remaining_yaw = delta_yaw;
        delta_yaw -= (delta_yaw > PI) ? TWO_PI : ((delta_yaw < -PI) ? -TWO_PI : 0.0f);
        cmd->remaining_yaw = delta_yaw;
        step = cmd->slots[4].value.as_f32;
        if (!(delta_yaw > 0.0f)) {
            step = -step;
        }
        cmd->step_yaw = step;
        cmd->timer = 0;
        if (cmd->slots[3].value.as_s32 < 2) {
            cmd->slots[3].value.as_s32 = 1;
        }
        cmd->state_flags |= 1;
    }

    if (cmd->slots[5].value.as_s32 & 0xF) {
        gfx_update_model_anim((s32)(uintptr_t)entity);
    }

    prev_rem = cmd->remaining_yaw;
    if (cmd->timer < cmd->slots[3].value.as_s32) {
        f32 ratio = (f32)cmd->timer / (f32)cmd->slots[3].value.as_s32;

        cmd->timer += 1;
        entity->yaw += cmd->step_yaw * ratio;
        cmd->remaining_yaw -= cmd->step_yaw * ratio;
    } else {
        entity->yaw += cmd->step_yaw;
        cmd->remaining_yaw -= cmd->step_yaw;
    }

    if ((prev_rem * cmd->remaining_yaw) <= 0.0f) {
        cmd->active = 0;
        yaw = cmd->target_yaw;
    } else {
        f32 cur_yaw = entity->yaw;

        yaw = cur_yaw + ((cur_yaw > PI) ? -TWO_PI : ((cur_yaw < -PI) ? TWO_PI : 0.0f));
    }
    entity->yaw = yaw;
}
