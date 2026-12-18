/* Scripted clear color, screen fade, camera anchor backup, sync flag, and entity animation opcodes. */
#include "common.h"
#include "save/save_scene_ops.h"

void save_op_set_clear_color(SaveSceneOpCmd *cmd) {
    SaveSceneFogEnv *fog = &stage_control->fog;
    f32 red = cmd->slots[0].value.as_f32;
    f32 green = cmd->slots[1].value.as_f32;
    f32 blue = cmd->slots[2].value.as_f32;
    u64 clear_rgbaq = (u64)red
                    | ((u64)green << 8)
                    | ((u64)blue << 16)
                    | ((u64)0x80 << 24)
                    | ((u64)1 << 32);

    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
    fog->fog_red = (s32)(u32)red;
    fog->fog_green = (s32)(u32)green;
    fog->fog_blue = (s32)(u32)blue;
    cmd->active = 0;
}

void save_op_reset_clear_color(SaveSceneOpCmd *cmd) {
    u64 clear_rgbaq;

    Vector_CopyQuadword(&stage_control->fog.fog_red, stage_default_fog_rgb);
    clear_rgbaq = (u64)stage_default_clear_color[0]
                | ((u64)stage_default_clear_color[1] << 8)
                | ((u64)stage_default_clear_color[2] << 16)
                | ((u64)0x80 << 24)
                | ((u64)1 << 32);
    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
    cmd->active = 0;
}

void save_op_fade_mode4(SaveSceneOpCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 4;
        game_work_state.fade_alpha = 0;
        game_work_state.fade_speed = cmd->slots[0].value.as_u8;
        cmd->step = 1;
    }
    if (game_work_state.fade_alpha >= 0xFF) {
        cmd->active = 0;
    }
}

void save_op_fade_mode5(SaveSceneOpCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 5;
        game_work_state.fade_alpha = 0;
        game_work_state.fade_speed = cmd->slots[0].value.as_u8;
        cmd->step = 1;
    }
    if (game_work_state.fade_alpha >= 0xFF) {
        cmd->active = 0;
    }
}

void save_op_calc_camera_dist_sq(SaveSceneOpCmd *cmd) {
    f32 delta_x = cmd->slots[0].value.as_f32 - game_camera[0];
    f32 delta_z = cmd->slots[2].value.as_f32 - game_camera[2];

    save_w32_j_write_target_f32((SaveW32JTarget *)&cmd->slots[2].target, (delta_x * delta_x) + (delta_z * delta_z));
    cmd->active = 0;
}

void save_op_set_camera_anchor_backup(SaveSceneOpCmd *cmd) {
    save_camera_anchor_backup.active_flag = cmd->slots[0].value.as_s32;
    save_camera_anchor_backup.mode_flag = cmd->slots[6].value.as_u8;
    cmd->active = 0;
    save_camera_anchor_backup.vec0[0] = cmd->slots[1].value.as_f32;
    save_camera_anchor_backup.vec0[1] = cmd->slots[2].value.as_f32;
    save_camera_anchor_backup.vec0[2] = cmd->slots[3].value.as_f32;
    save_camera_anchor_backup.vec1[0] = cmd->slots[4].value.as_f32;
    save_camera_anchor_backup.vec1[1] = cmd->slots[5].value.as_f32;
}

void save_op_wait_sync_flag(SaveSceneOpCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.script_sync_flag = 1;
        cmd->step = 1;
    }
    if (game_work_state.script_sync_flag == 0) {
        cmd->active = 0;
    }
}

void save_op_step_entity_anim(SaveSceneOpCmd *cmd) {
    void *entity = (void *)(s64)script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);

    gfx_update_model_anim(entity);
    if (cmd->slots[2].value.as_s32 == -1) {
        while (tex_ops_c_is_anim_finished(entity) == 0) {
            gfx_update_model_anim(entity);
        }
    } else {
        cmd->slots[2].value.as_s32 -= 1;
        while (cmd->slots[2].value.as_s32 != 0) {
            gfx_update_model_anim(entity);
            cmd->slots[2].value.as_s32 -= 1;
        }
    }
    cmd->active = 0;
}
