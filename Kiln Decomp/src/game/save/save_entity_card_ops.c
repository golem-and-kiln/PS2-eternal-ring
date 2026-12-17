/* Scripted entity movement/turn opcodes, CD archive reads, memory card prompts, and save packing. */
#include "common.h"
#include "save/save_entity_card_ops.h"
#include <math.h>

static void save_copy_cstr(char *dst, const char *src) {
    while (*src != '\0') {
        *dst = *src;
        dst++;
        src++;
    }
    *dst = '\0';
}

static f32 save_wrap_angle_pi(f32 angle) {
    if (3.1415927410125732f < angle) {
        return angle - 6.2831854820251465f;
    }
    if (angle < -3.1415927410125732f) {
        return angle + 6.2831854820251465f;
    }
    return angle;
}

void save_op_move_entity_step(SaveEntityMoveCmd *cmd) {
    s32 entity_addr = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    SaveTargetActorPose *entity = (SaveTargetActorPose *)(s64)entity_addr;

    if (entity == NULL) {
        cmd->active = 0;
        return;
    }

    entity->pos[0] += cmd->slots[2].value.as_f32;
    entity->pos[1] += cmd->slots[3].value.as_f32;
    entity->pos[2] += cmd->slots[4].value.as_f32;
    if ((cmd->slots[6].value.as_s32 & 0xF) != 0) {
        gfx_update_model_anim(entity_addr);
    }

    cmd->slots[5].value.as_s32 -= 1;
    if (cmd->slots[5].value.as_s32 == 0) {
        cmd->active = 0;
    }
}

void save_op_move_entity_to_pos(SaveEntityMoveCmd *cmd) {
    s32 entity_addr;
    SaveTargetActorPose *entity;
    f32 target_yaw;
    f32 delta_yaw;
    f32 step_yaw;
    f32 move_step;
    f32 abs_rem;
    f32 wrapped_yaw;
    f32 delta_x;
    f32 delta_z;
    f32 radius;
    s32 timer;
    s32 turn_accel;
    s32 move_accel;

    if (!(cmd->state_flags & 1)) {
        cmd->timer = 0;
        cmd->duration = cmd->slots[6].value.as_s32;
        cmd->state_flags |= 1;
        cmd->slots[5].value.as_f32 = save_ui_a_deg_to_rad(cmd->slots[5].value.as_f32);
    }

    entity_addr = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    entity = (SaveTargetActorPose *)(s64)entity_addr;
    if (entity == NULL) {
        cmd->active = 0;
        return;
    }

    target_yaw = atan2f(-(cmd->slots[8].value.as_f32 - entity->pos[0]),
                        -(cmd->slots[9].value.as_f32 - entity->pos[2]));
    cmd->remaining_yaw = target_yaw;
    cmd->target_yaw = target_yaw;
    delta_yaw = target_yaw - entity->rot[1];
    cmd->remaining_yaw = delta_yaw;
    delta_yaw = save_wrap_angle_pi(delta_yaw);
    cmd->remaining_yaw = delta_yaw;

    step_yaw = cmd->slots[5].value.as_f32;
    if (!(delta_yaw > 0.0f)) {
        step_yaw = -step_yaw;
    }
    cmd->step_yaw = step_yaw;

    timer = cmd->timer;
    turn_accel = cmd->slots[4].value.as_s32;
    if (timer < turn_accel) {
        if (turn_accel <= 0) {
            cmd->active = 0;
            return;
        }
        entity->rot[1] += step_yaw * ((f32)timer / (f32)turn_accel);
    } else {
        entity->rot[1] += step_yaw;
    }

    move_accel = cmd->slots[2].value.as_s32;
    if (timer < move_accel) {
        if (move_accel <= 0) {
            cmd->active = 0;
            return;
        }
        move_step = cmd->slots[3].value.as_f32 * ((f32)timer / (f32)move_accel);
    } else {
        move_step = cmd->slots[3].value.as_f32;
    }

    cmd->timer = timer + 1;
    if ((cmd->slots[7].value.as_s32 & 0xF) != 0) {
        gfx_update_model_anim(entity_addr);
    }

    abs_rem = cmd->remaining_yaw;
    if (!(abs_rem > 0.0f)) {
        abs_rem = -abs_rem;
    }
    cmd->remaining_yaw = abs_rem;
    if (abs_rem < cmd->slots[5].value.as_f32) {
        entity->rot[1] = cmd->target_yaw;
    }

    wrapped_yaw = save_wrap_angle_pi(entity->rot[1]);
    entity->rot[1] = wrapped_yaw;

    delta_x = cmd->slots[8].value.as_f32 - entity->pos[0];
    delta_z = cmd->slots[9].value.as_f32 - entity->pos[2];
    radius = cmd->slots[10].value.as_f32;
    if (((delta_x * delta_x) + (delta_z * delta_z)) < (radius * radius)) {
        s32 snap_mode = cmd->slots[11].value.as_s32;

        switch (snap_mode) {
        case 0:
            entity->pos[0] -= move_step * sinf(wrapped_yaw);
            entity->pos[2] -= move_step * cosf(entity->rot[1]);
            break;
        case 1: {
            f32 rem_frames = (f32)cmd->duration;

            entity->pos[0] += delta_x / rem_frames;
            entity->pos[2] += delta_z / rem_frames;
            break;
        }
        case 2:
            cmd->active = 0;
            return;
        default:
            break;
        }
    } else {
        entity->pos[0] -= move_step * sinf(wrapped_yaw);
        entity->pos[2] -= move_step * cosf(entity->rot[1]);
    }

    cmd->duration -= 1;
    if (cmd->duration == 0) {
        if (cmd->slots[11].value.as_s32 == 1) {
            entity->pos[0] = cmd->slots[8].value.as_f32;
            entity->pos[2] = cmd->slots[9].value.as_f32;
        }
        cmd->active = 0;
    }
}

void save_op_turn_entity_to_camera(SaveEntityMoveCmd *cmd) {
    s32 entity_addr = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    SaveTargetActorPose *entity = (SaveTargetActorPose *)(s64)entity_addr;
    f32 prev_rem;
    f32 turn_delta;

    if (entity == NULL) {
        cmd->active = 0;
        return;
    }

    if (!(cmd->state_flags & 1)) {
        f32 target_yaw = atan2f(-(game_camera.pos[0] - entity->pos[0]), -(game_camera.pos[2] - entity->pos[2]));
        f32 delta_yaw;
        f32 step_yaw;

        cmd->remaining_yaw = target_yaw;
        cmd->target_yaw = target_yaw;
        delta_yaw = target_yaw - entity->rot[1];
        cmd->remaining_yaw = delta_yaw;
        delta_yaw = save_wrap_angle_pi(delta_yaw);
        cmd->remaining_yaw = delta_yaw;

        step_yaw = save_ui_a_deg_to_rad(cmd->slots[3].value.as_f32);
        cmd->slots[3].value.as_f32 = step_yaw;
        if (!(cmd->remaining_yaw > 0.0f)) {
            step_yaw = -step_yaw;
        }
        cmd->step_yaw = step_yaw;
        cmd->timer = 0;
        if (cmd->slots[2].value.as_s32 < 2) {
            cmd->slots[2].value.as_s32 = 1;
        }
        cmd->state_flags |= 1;
    }

    prev_rem = cmd->remaining_yaw;
    if (cmd->timer < cmd->slots[2].value.as_s32) {
        f32 ratio = (f32)cmd->timer / (f32)cmd->slots[2].value.as_s32;

        cmd->timer += 1;
        turn_delta = cmd->step_yaw * ratio;
        entity->rot[1] += turn_delta;
    } else {
        turn_delta = cmd->step_yaw;
        entity->rot[1] += turn_delta;
    }
    cmd->remaining_yaw -= turn_delta;

    if ((prev_rem * cmd->remaining_yaw) <= 0.0f) {
        entity->rot[1] = cmd->target_yaw;
        cmd->active = 0;
    } else {
        entity->rot[1] = save_wrap_angle_pi(entity->rot[1]);
    }
}

s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait) {
    if (cd_archive_state.sector_count != 0) {
        return 1;
    }

    cd_archive_state.sector_count = sector_count;
    cd_archive_state.active_entry = entry_index + 1;
    cd_archive_state.read_mode.trycount = 0;
    cd_archive_state.read_mode.spindlctrl = 0;
    cd_archive_state.read_mode.datapattern = 0;
    cd_archive_state.read_mode.pad = 0;
    cd_archive_state.last_completed = 0;
    cd_archive_state.read_buf = dst_buf;
    FlushCache(0);

    while (sceCdRead((s32)(cd_archive_state.base_lsn + cd_archive_entries[entry_index].offset + 0x10),
                     (s32)cd_archive_entries[entry_index].sectors, dst_buf, &cd_archive_state.read_mode) == 0) {
    }

    if (sync_wait != 0) {
        sceCdSync(0);
        FlushCache(0);
        cd_archive_state.active_entry = 0;
        cd_archive_state.sector_count = 0;
    }
    return 0;
}

s32 save_mc_show_card_status_prompt(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    if (mc_save_work.pending_op == 0) {
        if ((mc_save_work.card_type == 1) || (mc_save_work.card_type == 3)) {
            McSave_DrawPromptBox((const s8 *)"Please insert MEMORY CARD(PS2)", 0x64, 0x14);
        } else {
            McSave_DrawPromptBox((const s8 *)"No MEMORY CARD(PS2) detected.", 0x64, 0x11);
        }
    } else if ((mc_save_work.pending_op == 4) && (mc_save_work.info_checked != 0)) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(0x48, 0x64, 0x1B8, 0xC, 0xFF);
            item_act_h_draw_text_fmt_a(0xA2, 0x6E, (s32)(s64)"MEMORY CARD(PS2) removed.", 0);
            item_act_h_draw_text_fmt_a(0xE8, 0x7A, (s32)(s64)"Load failed.", 0);
        } else {
            item_w44_h_draw_panel_default(0x28, 0x64, 0x1F4, 0xC, 0xFF);
            item_act_h_draw_text_fmt_a(0x98, 0x6E, (s32)(s64)"MEMORY CARD(PS2) removed.", 0);
            item_act_h_draw_text_fmt_a(0x78, 0x7A, (s32)(s64)"Validity of data not guaranteed.", 0);
        }
    } else {
        McSave_DrawPromptBox((const s8 *)"MEMORY CARD(PS2) removed.", 0x64, 0x12);
    }

    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}

s32 save_mc_show_no_space_prompt(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    item_w44_h_draw_panel_default(0x50, 0x64, 0x1A4, 0xC, 0xFF);
    item_act_h_draw_text_fmt_a(0xA0, 0x6E, (s32)(s64)"Not enough space for save.", 0);
    item_act_h_draw_text_fmt_a(0xC8, 0x7A, (s32)(s64)"Min. 100KB needed.", 0);
    if ((pad_buttons_held.raw & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }
    return result;
}

void save_pack_game_state_buffer(void) {
    SavePackBuffer *pack_buf = (SavePackBuffer *)stage_asset_buf_a;

    Memory_ZeroWords(pack_buf, 0x3A00);
    core_w44_d_sync_slot_transforms();
    Vector_Copy(save_camera_anchor.vec0, game_camera.pos);
    Vector_Copy(save_camera_anchor.vec1, game_camera.rot);
    save_camera_anchor.active_flag = current_stage_id;
    Memory_CopyWords(pack_buf->clock_state, game_clock_state, 6);
    Memory_CopyWords(pack_buf->render_work, &player_render_work, 0x80);
    Memory_CopyWords(pack_buf->game_work, &game_work_state, 0x140);
    Memory_CopyWords(pack_buf->field_state_a, stage_world_flags, 0x640);
    Memory_CopyWords(pack_buf->field_state_b, stage_field_state_b, 0x190);
    Memory_CopyWords(pack_buf->field_state_c, stage_entity_spawn_flags, 0x320);
    Memory_CopyWords(pack_buf->camera_anchor, &save_camera_anchor, 0x10);
    Memory_CopyWords(pack_buf->map_state_a, stage_prop_placements, 0x1400);
    Memory_CopyWords(pack_buf->map_state_b, stage_actor_placements, 0x1400);
    Memory_CopyWords(pack_buf->item_flags_a, ring_icon_flags, 4);
    Memory_CopyWords(pack_buf->item_flags_b, item_icon_flags, 0x20);
    Memory_CopyWords(pack_buf->ring_counts, ring_owned_counts, 0x20);
    Memory_CopyWords(pack_buf->magic_levels, magic_level_table, 0x10);
    pack_buf->valid = 1;
    FlushCache(0);
}

void save_build_mc_icon_sys(void) {
    SaveIconSysBuffer *icon_sys;
    const char *icon_names[3];
    s32 bg_color[4][4];
    f32 light_dir[3][4];
    f32 light_color[3][4];
    f32 ambient[4];
    s32 slot_dir;
    s32 i;

    for (i = 0; i < 3; i++) {
        icon_names[i] = save_icon_sys_filenames[i];
    }
    for (i = 0; i < 4; i++) {
        s32 j;

        for (j = 0; j < 4; j++) {
            bg_color[i][j] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        s32 j;

        for (j = 0; j < 4; j++) {
            light_dir[i][j] = save_icon_sys_light_dirs[i][j];
            light_color[i][j] = save_icon_sys_light_colors[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        ambient[i] = save_icon_sys_ambient[i];
    }

    bg_color[0][0] = 0x80;
    bg_color[1][1] = 0x80;
    bg_color[2][2] = 0x80;
    bg_color[3][0] = 0x80;
    bg_color[3][1] = 0x80;
    bg_color[3][2] = 0x80;

    icon_sys = (SaveIconSysBuffer *)stage_asset_buf_a;
    Memory_ZeroWords(icon_sys, 0xF4);
    icon_sys->head_magic = save_icon_sys_magic.head_magic;
    icon_sys->head_flag = save_icon_sys_magic.head_flag;

    slot_dir = mc_save_work.slot_to_dir[mc_save_work.active_slot];
    save_icon_sys_title_sjis[0x1F] = (u8)(slot_dir + 0x50);
    save_icon_sys_title_sjis[0x27] = (u8)((game_work_state.level / 10) + 0x4F);
    save_icon_sys_title_sjis[0x29] = (u8)((game_work_state.level % 10) + 0x4F);
    save_icon_sys_title_sjis[0x3F] = game_work_state.save_badge;
    Memory_CopyWords(icon_sys->title_name, save_icon_sys_title_sjis, 0x11);

    icon_sys->trans_rate = 0x60;
    icon_sys->offs_lf = 0x20;
    for (i = 0; i < 4; i++) {
        Vector_CopyQuadword(icon_sys->bg_color[i], bg_color[i]);
    }
    for (i = 0; i < 3; i++) {
        Vector_Copy(icon_sys->light_dir[i], light_dir[i]);
    }
    for (i = 0; i < 3; i++) {
        Vector_Copy(icon_sys->light_color[i], light_color[i]);
    }
    Vector_Copy(icon_sys->ambient, ambient);
    save_copy_cstr(icon_sys->icon_name, icon_names[0]);
    save_copy_cstr(icon_sys->icon_copy_name, icon_names[1]);
    save_copy_cstr(icon_sys->icon_del_name, icon_names[2]);
}
