/* Screen status overlays, actor range/damage helpers, and memory card save state machine. */
#include "common.h"
#include "ui/ui_overlay_and_mc_save.h"

static void ui_apply_poison_hp_drain(void) {
    if (game_work_state.cur_hp > 2) {
        game_work_state.cur_hp -= 2;
    } else {
        game_work_state.cur_hp = 0;
    }
}

void ui_draw_damage_flash_and_shake(void) {
    u16 timer = game_work_state.damage_flash_timer;
    s32 alpha;

    if (timer >= 0x11U) {
        alpha = (4 - (timer & 3)) * 0x18;
    } else {
        alpha = timer * 4;
    }
    Sprite_DrawFullscreenQuad(0xFF, 0, 0, alpha);
    timer = game_work_state.damage_flash_timer;
    game_camera.rot[0] += (f32)timer * sin_cos_table[(timer & 3) << 10] * 0.001f;
    game_work_state.damage_flash_timer -= 1;
}

void ui_update_poison_overlay_and_drain(s32 enabled) {
    s16 phase;
    s16 alpha;

    if (game_work_state.clock_pause_b != 0) {
        return;
    }

    phase = (s16)(game_work_state.poison_timer % 0x80);
    alpha = (phase >= 0x41) ? (s16)(0x80 - phase) : phase;
    if (alpha >= 0x39) {
        game_camera.rot[0] += (f32)alpha * sin_cos_table[(alpha % 4) << 10] * 0.0001f;
        if (phase == 0x40) {
            ui_apply_poison_hp_drain();
        }
    }
    if (alpha < 8) {
        game_camera.rot[0] += (f32)(0x40 - alpha) * sin_cos_table[(alpha % 4) << 10] * 0.0001f;
        if (phase == 1) {
            ui_apply_poison_hp_drain();
        }
    }
    if (enabled != 0) {
        Sprite_DrawFullscreenQuad(0, 0xA0, 0, alpha);
    }
}

void ui_draw_status_pulse_gray(s32 enabled) {
    s32 alpha;

    if (enabled != 0) {
        gfx_set_gs_alpha(0, 1, 0, 1, 0, 2);
        alpha = (s16)(player_status_timer_c[0] % 0x80);
        if (alpha >= 0x41) {
            alpha = 0x80 - alpha;
        }
        Sprite_DrawFullscreenQuad(0xA0, 0xA0, 0xA0, alpha);
    }
}

void ui_apply_actor_pending_damage(UiOverlayActorSlot *slot) {
    s32 apply_damage = slot->health;

    if ((s16)slot->damage_accum < slot->health) {
        apply_damage = slot->damage_accum;
    }
    slot->health -= (s16)apply_damage;
}

s32 ui_update_actor_range_and_model_flag(UiOverlayActorSlot *slot) {
    f32 diff[4];
    f32 dist_sq;
    UiOverlayActor *actor = slot->actor;

    Vector_Subtract(diff, actor->pos, &game_camera);
    dist_sq = (diff[0] * diff[0]) + (diff[2] * diff[2]);
    if (actor->cam_dist_limit > 400.0f) {
        return 0;
    }

    if ((actor->range_sq > 1.0f) && (dist_sq > actor->range_sq)) {
        if ((actor->flags & 0x40U) == 0U && (slot->on_out_of_range != NULL)) {
            slot->on_out_of_range(slot);
        }
        actor->flags |= 0x43U;
        return 1;
    }

    if (actor->model_index == 0xFFFFU) {
        return 1;
    }

    if ((((UiOverlayModelSlot *)(s64)stage_model_slots)[actor->model_index].flags & 0x20U) != 0U) {
        actor->flags |= 0x20U;
        return 1;
    }

    actor->flags &= 0xFFDFU;
    if ((actor->flags & 0x40U) != 0U && (slot->on_in_range != NULL)) {
        slot->on_in_range(slot);
    }
    actor->flags &= 0xFFBCU;
    return 0;
}

s32 ui_mc_save_step_dispatch(void) {
    s32 result = 0;
    s32 next_op;

    item_w44_h_clear_icon_flag();
    next_op = mc_save_work.current_op;
    switch (next_op) {
    case 0:
        next_op = mc_save_step_init_check();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 1:
        next_op = mc_save_step_scan_slots();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 2:
        item_w44_h_set_icon_flag();
        next_op = mc_save_step_select_slot_init();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 3:
        next_op = mc_save_step_select_slot();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 4:
        if (mc_save_work.mode != 0) {
            next_op = mc_save_step_load_slot();
        } else {
            next_op = mc_save_step_save_slot();
        }
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 0x64:
        if (mc_save_work.mode != 0) {
            result = (McSave_ShowNoSavedData() == -1) ? -1 : 0;
        } else {
            next_op = mc_save_step_confirm_overwrite();
        }
        break;
    case 0xC8:
        next_op = mc_save_step_format_card();
        break;
    case 0x12C:
        next_op = mc_save_step_confirm_format();
        break;
    case 0x3E8: {
        s32 cancel_res = mc_save_step_confirm_cancel();
        if (cancel_res == -1) {
            mc_save_work.info_checked = 0;
            next_op = 0;
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
        } else {
            result = (cancel_res == -2) ? -1 : 0;
        }
        break;
    }
    case 0x7D0:
    case 0x2710:
        result = (save_mc_show_card_status_prompt() == -1) ? -1 : 0;
        break;
    case 0xBB8:
        result = (McSave_ShowFormatFailed() == -1) ? -1 : 0;
        break;
    case 0xFA0:
        result = (McSave_ShowLoadFailed() == -1) ? -1 : 0;
        break;
    case 0x4E20:
        result = (McSave_ShowInsertCard() == -1) ? -1 : 0;
        break;
    case 0x5208:
        result = (McSave_ShowNoCard() == -1) ? -1 : 0;
        break;
    case 0x7530:
        result = (save_mc_show_no_space_prompt() == -1) ? -1 : 0;
        break;
    case 0x9C40:
        if (mc_save_work.mode != 0) {
            McSave_DrawPromptBox((const s8 *)" Load Data failed.", 0x64, 0xF);
        } else {
            McSave_DrawPromptBox((const s8 *)" Save Data failed.", 0x64, 0xF);
        }
        if ((pad_buttons_held.raw & 0x2000U) != 0U) {
            result = (pad_buttons_pressed & 0x2000) ? -1 : 0;
        }
        break;
    default:
        break;
    }

    mc_save_work.current_op = next_op;
    if ((mc_save_work.mc_state != 0) && (sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1)) {
        mc_save_work.sync_done = mc_save_work.sync_cmd;
    }

    if (mc_save_work.current_op == -1) {
        return -1;
    }
    if (mc_save_work.current_op == -2) {
        return 1;
    }
    mc_save_work.frame_counter += 1;
    return result;
}

s32 ui_mc_save_probe_card_dir(void) {
    s32 sync_res;

    switch (mc_save_work.card_type) {
    case 0:
        return 0x2710;
    case 1:
    case 3:
        return 0x4E20;
    default:
        break;
    }

    if (mc_save_work.info_checked != 0) {
        return 1;
    }

    if ((mc_save_work.mc_state == 0) && (McSave_RequestDir() == 0)) {
        mc_save_work.info_checked = 0;
        mc_save_work.mc_state = 0xD;
        mc_save_work.sync_done = 0;
        mc_save_work.file_count = 0;
    }

    if ((mc_save_work.mc_state != 0xD) || (mc_save_work.sync_done == 0)) {
        return 1;
    }

    sync_res = mc_save_work.sync_result;
    if (sync_res >= 0) {
        mc_save_work.file_count = sync_res;
        mc_save_work.info_checked = 1;
        mc_save_work.total_to_load = 0;
        mc_save_work.active_slot = 0;
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 0;
        mc_save_work.sub_step = 0;
        mc_save_work.loaded_count = 0;
        return 2;
    }

    switch (sync_res) {
    case -1:
        return 0x3E8;
    case -2:
        if (mc_save_work.card_type == 2) {
            mc_save_work.slot_has_data[mc_save_work.port] = 1;
            return 3;
        }
        mc_save_work.slot_has_data[mc_save_work.port] = 0;
        return 0x7D0;
    case -3:
        return 0x7D0;
    default:
        return (sync_res <= -0xB) ? 0x7D0 : 1;
    }
}

s32 ui_mc_save_poll_card_slots(void) {
    s32 result = 0;
    s32 cur_op = mc_save_work.current_op;

    if (cur_op == 0) {
        if ((mc_save_work.mc_state == 0) && (McSave_RequestCardInfo() == 0)) {
            mc_save_work.sync_done = 0;
            mc_save_work.mc_state = 1;
        }
        if ((mc_save_work.mc_state == 1) && (mc_save_work.sync_done != 0)) {
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.info_checked = 0;
            mc_save_work.current_op = 1;
            if (((mc_save_work.sync_result == -2) || (mc_save_work.sync_result == 0)) && (mc_save_work.card_type == 2)) {
                result = 1;
                mc_save_work.slot_has_data[mc_save_work.port] = 1;
            } else {
                if (mc_save_work.sync_result != -2) {
                    mc_save_work.card_free_kb[mc_save_work.port] = 0;
                }
                mc_save_work.slot_has_data[mc_save_work.port] = 0;
                result = 0;
            }
        }
    } else if (cur_op == 1) {
        if ((mc_save_work.card_type == 2) && (mc_save_work.slot_has_data[mc_save_work.port] != 0)) {
            s32 dir_status = ui_mc_save_probe_card_dir();
            if (dir_status != cur_op) {
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 0;
                if (dir_status == 2) {
                    mc_save_work.card_free_kb[mc_save_work.port] =
                        mc_save_work.free_blocks + (mc_save_work.file_count * 0x64);
                } else {
                    mc_save_work.card_free_kb[mc_save_work.port] = 0x1F40;
                }
                mc_save_work.current_op = 0;
                mc_save_work.port = (mc_save_work.port == 0);
                mc_save_work.op_seq += 1;
            }
        } else {
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.info_checked = 0;
            mc_save_work.card_free_kb[mc_save_work.port] = 0;
            mc_save_work.slot_has_data[mc_save_work.port] = 0;
            mc_save_work.current_op = 0;
            mc_save_work.port = (mc_save_work.port == 0);
            mc_save_work.op_seq += 1;
        }
    }

    if (sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1) {
        mc_save_work.sync_done = mc_save_work.sync_cmd;
    }
    return result;
}
