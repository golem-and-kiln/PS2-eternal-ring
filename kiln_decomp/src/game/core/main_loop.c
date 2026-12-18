/* Main boot sequence, memory card prompt, stage load/gameplay loop, frame timers, and arena reset. */
#include "common.h"
#include "core/main_loop.h"
#include "eeregs.h"
#include "input/pad_poll.h"

enum MainReloadPhase {
    MAIN_PHASE_TITLE = 0,
    MAIN_PHASE_RESET_CAMERA = 1,
    MAIN_PHASE_LOAD_STAGE = 2
};

int main(void) {
    s32 skip_intro_flag = 0;
    s32 reload_phase;
    s32 prompt_choice;
    s32 has_card;
    s32 title_arg;
    s32 title_mode;
    s32 menu_result;
    u8 *stage_arena_end;
    s8 stream_state;
    u8 exit_mode;

    __main();
    game_frame_counter = 0;
    Boot_InitHardware();
    core_init_display_and_matrices();
    Texture_SendTexFlush();
    Boot_InitSubsystems();
    GamePad_Init();
    sceGsSyncV(0);
    sceGsSyncV(0);

    do {
        prompt_choice = 0;
        Memory_ZeroWords(&mc_save_work, 0x140);
        while (mc_save_work.op_seq < MAIN_MC_WAIT_STEPS) {
            ui_mc_save_poll_card_slots(&mc_save_work);
        }

        has_card = (mc_save_work.slot_has_data[0] != 0 || mc_save_work.slot_has_data[1] != 0);
        if (!has_card || (mc_save_work.card_free_kb[0] < MAIN_MC_MIN_FREE_KB &&
                          mc_save_work.card_free_kb[1] < MAIN_MC_MIN_FREE_KB)) {
            for (;;) {
                Display_SwapBuffers();
                Pad_Update();
                input_poll_pad_and_rumble();
                pad_buttons_pressed = ~(s32)pad_buttons_held.raw;
                pad_buttons_held.parts.low = pad_report.held;
                FlushCache(0);
                sceGsSyncPath(0, 0);
                Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
                sceGsSyncPath(0, 0);

                has_card = (mc_save_work.slot_has_data[0] != 0 || mc_save_work.slot_has_data[1] != 0);
                if (!has_card) {
                    if (prompt_choice == 0) {
                        McSave_DrawColoredPromptBox("Can't save without MEMORY CARD(PS2).", 0x64, 0x18);
                        item_act_g_draw_element_icon(1, 0xDC, 0x8C, 0xFFFFFC, 0x80, 0x80);
                        item_draw_font_text_blend(0xFA, 0x8C, mc_prompt_ok_text);
                        item_act_g_draw_element_icon(0, 0x12C, 0x8C, 0xFFFFFC, 0x80, 0x80);
                        item_draw_font_text_blend(0x14A, 0x8C, "Re-check");
                    }
                } else if (prompt_choice == 0) {
                    ui_draw_prompt_box(0x50, 0x64, 0xFFFFFA, 0x1A4, 0xC, 0xFF);
                    item_draw_font_text_blend(0x6C, 0x6E, "Not enough space for save.");
                    item_draw_font_text_blend(0xCC, 0x7A, "Min. 100KB needed.");
                    item_act_g_draw_element_icon(0, 0xDC, 0xA0, 0xFFFFFC, 0x80, 0x80);
                    item_draw_font_text_blend(0xFA, 0xA0, mc_prompt_ok_text);
                    item_act_g_draw_element_icon(1, 0x12C, 0xA0, 0xFFFFFC, 0x80, 0x80);
                    item_draw_font_text_blend(0x14A, 0xA0, "Re-check");
                }

                if ((pad_buttons_held.raw & PAD_CROSS) != 0 && (pad_buttons_pressed & PAD_CROSS) != 0) {
                    prompt_choice++;
                }
                if ((pad_buttons_held.raw & PAD_CIRCLE) != 0 && (pad_buttons_pressed & PAD_CIRCLE) != 0) {
                    prompt_choice--;
                }
                if (prompt_choice >= 4 || prompt_choice < -3) {
                    break;
                }
                if (prompt_choice > 0) {
                    prompt_choice++;
                }
                if (prompt_choice < 0) {
                    prompt_choice--;
                }

                Sound_StepAndPollBgm();
                FlushCache(0);
                while ((*D2_CHCR & D_CHCR_STR) != 0) {
                }
                sceGsSyncPath(0, 0);
                TextLog_Flush();
            }
        }
    } while (prompt_choice < 0);

    reload_phase = MAIN_PHASE_TITLE;

    for (;;) {
        if (reload_phase == MAIN_PHASE_TITLE) {
            Texture_PreloadArea();
            title_arg = skip_intro_flag;
            for (;;) {
                title_mode = core_run_title_menu(title_arg);
                if (title_mode == 1) {
                    skip_intro_flag = 1;
                    System_ClearWorkBuffers();
                    sceGsSetDefDBuff(&game_dbuff, 0, 0x280, 0xE0, 0, 0, 1);
                    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 0, title_mode);
                    gfx_backup_framebuffer_vram();
                    menu_result = core_run_pause_menu(2);
                    sceGsSetDefDBuff(&game_dbuff, 0, 0x280, 0xE0, 3, 0x31, 1);
                    title_arg = skip_intro_flag;
                    if (menu_result == MAIN_MENU_EXIT_LOAD) {
                        core_w44_b_init_stage_resources();
                        reload_phase = MAIN_PHASE_LOAD_STAGE;
                        break;
                    }
                } else {
                    System_ClearWorkBuffers();
                    Movie_PlayText0();
                    save_camera_anchor.active_flag = MAIN_STAGE_NEW_GAME;
                    item_w29_c_load_stage_data(memory_stage_pool_base, 1);
                    item_w29_c_init_stage_model(stage_model_work, memory_stage_pool_base, 1);
                    item_icon_slot1_flag = 1;
                    ring_icon_slot1_flag = 1;
                    reload_phase = MAIN_PHASE_RESET_CAMERA;
                    break;
                }
            }
        }

        if (reload_phase == MAIN_PHASE_RESET_CAMERA) {
            Movie_UnusedStub();
            save_camera_anchor.vec1[3] = 1.0f;
            save_camera_anchor.mode_flag = 1;
            save_camera_anchor.vec0[1] = -150.0f;
            save_camera_anchor.vec0[0] = 0.0f;
            save_camera_anchor.vec0[2] = 0.0f;
            save_camera_anchor.vec0[3] = 1.0f;
            save_camera_anchor.vec1[0] = 0.0f;
            save_camera_anchor.vec1[1] = 0.0f;
            save_camera_anchor.vec1[2] = 0.0f;
            libdev_recalc_player_elem_stats();
            reload_phase = MAIN_PHASE_LOAD_STAGE;
        }

        do {
            core_w43_i_init_player_render();
            current_stage_id = save_camera_anchor.active_flag;
            Memory_ConfigureArenas(save_camera_anchor.mode_flag);
            item_hud_reset_overlays_and_charge();
            core_w43_i_reset_camera_vectors();
            stage_arena_end = core_load_stage_package(current_stage_id, memory_arena->primary_base);
            memory_arena->primary_base = stage_arena_end;
        } while (stage_arena_end == NULL);

        item_load_extra_voice();
        item_load_bgm_bank();
        core_init_stage_entities(current_stage_id);
        if (voice_adx_searched == 0) {
            while (sceCdSearchFile(&voice_adx_file_info, "\\VOICE\\VOICEALL.ADX;1") == 0) {
            }
            voice_adx_searched = 1;
        }
        Sound_PlayStreamedChunk(current_stage_id);
        skip_intro_flag = 1;
        core_w32_d_reset_stage_and_spells();
        game_work_state.pad_mode_locked = 0;
        game_work_state.cam_anchor_flag_a = 0;
        Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);

        for (;;) {
            if (stage_freeze_timer != 0) {
                stage_freeze_timer--;
            }
            Display_SwapBuffers();
            if (game_work_state.cam_anchor_flag_b == MAIN_CAM_MODE_TRANS &&
                player_render_work.state_flag_170 == 0) {
                break;
            }

            Pad_Update();
            input_poll_pad_and_rumble();
            pad_buttons_held.raw = pad_report.held;
            pad_debug_buttons_held = pad_debug_report_held;
            if (game_work_state.cam_anchor_flag_b == MAIN_CAM_MODE_RELOAD ||
                game_work_state.cam_anchor_flag_b == MAIN_CAM_MODE_TITLE) {
                break;
            }

            if (game_work_state.stream_load_state == 0 && game_work_state.clock_pause_b == 0 &&
                player_render_work.pause_lock_flag == 0 && game_work_state.pad_mode_locked == 0 &&
                (pad_report.held & PAD_START) != 0 && (pad_buttons_pressed & PAD_START) != 0) {
                item_act_f_close_quick_item_bar();
                game_work_state.pad_mode_locked = 1;
            }

            if (game_work_state.cam_anchor_flag_b == MAIN_CAM_MODE_GAME) {
                core_step_frame_timers();
                if (stage_freeze_timer == 0) {
                    if (game_work_state.pad_mode_locked == 0) {
                        TimeOfDay_Tick();
                    }
                    core_step_world_lighting();
                    libdev_tick_script_vm_slots();
                }
                if (game_work_state.stream_load_state == 0) {
                    core_update_player_input();
                }
                core_update_room_visibility(current_stage_id);
                core_find_targeted_pickup();
                gfx_update_stage_scene_and_input();
                tex_ops_c_run_active_callbacks();
                effect_update_all_spells();
                ui_update_active_actor_slots_and_hp();
                particle_update_all();
                if (stage_meta_table[current_stage_id].indoor_fx_flag != 0) {
                    core_resolve_actor_stage_collisions();
                } else {
                    core_resolve_actor_stage_collisions_unzoned();
                }
                shockwave_update_all();
                entity_update_prop_drops();
            }

            core_render_stage_models(current_stage_id);
            Sound_StepAndPollBgm();
            entity_dispatch_stage_fx();
            core_render_stage_scene(current_stage_id);
            sceGsSyncPath(0, 0);

            stream_state = game_work_state.stream_load_state;
            if (stream_state == 1) {
                item_ring_craft_menu_init(memory_arena->voice_slot_id, memory_arena->tail_base);
                game_work_state.stream_load_state = 2;
                stream_state = 2;
            }
            if (stream_state == 2 && item_ring_craft_menu_update() == -1) {
                game_work_state.stream_load_state = 0;
            }
            if (game_work_state.stream_load_state == 0xA) {
                player_render_work.cutscene_stream_flag = 0;
                item_init_gem_shop_menu(current_stage_id != 0x46, memory_arena->tail_base);
                game_work_state.stream_load_state = 0x14;
            }
            if (game_work_state.stream_load_state == 0x14 && item_step_gem_shop_menu() == -1) {
                game_work_state.stream_load_state = 0;
                Sound_PlayStreamedChunk(current_stage_id);
            }

            if (game_work_state.cam_anchor_flag_b == MAIN_CAM_MODE_GAME) {
                game_work_state.hud_status_cur = item_update_dialog_script();
            } else if (game_work_state.cam_anchor_flag_b == MAIN_CAM_MODE_EVENT &&
                       core_update_pickup_pull_and_collect(&game_work_state) != 0) {
                game_work_state.clock_pause_b = 0;
                game_work_state.cam_anchor_flag_b = MAIN_CAM_MODE_GAME;
            }

            if (game_work_state.cam_anchor_flag_b != MAIN_CAM_MODE_TRANS &&
                !(game_work_state.area_mode_state == 3 && game_work_state.area_mode_timer >= 0xC8) &&
                game_work_state.pad_mode_locked == 0) {
                item_hud_update_and_draw(&game_work_state);
            }
            if (game_work_state.pad_mode_locked != 0) {
                game_work_state.pad_mode_locked++;
            }

            if (game_work_state.clock_pause_b == 0 && player_render_work.pause_lock_flag == 0 &&
                game_work_state.pad_mode_locked >= 3) {
                sceGsSetDefDBuff(&game_dbuff, 0, 0x280, 0xE0, 0, 0, 1);
                gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 0, 1);
                gfx_backup_framebuffer_vram();
                menu_result = core_run_pause_menu(game_work_state.menu_mode_trigger == 1);
                sceGsSetDefDBuff(&game_dbuff, 0, 0x280, 0xE0, 3, 0x30, 1);
                pad_buttons_pressed = 0;
                pad_buttons_held.raw = 0;
                gfx_restore_framebuffer_vram();
                core_recalc_equipped_ring_flags();
                game_work_state.menu_mode_trigger = 0;
                game_work_state.pad_mode_locked = 0;
                game_work_state.clock_pause_b = 0;
                if (menu_result == MAIN_MENU_EXIT_LOAD) {
                    Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
                    game_work_state.cam_anchor_flag_b = MAIN_CAM_MODE_RELOAD;
                }
                Sound_PlayStreamedChunk(current_stage_id);
                continue;
            }

            FlushCache(0);
            sceGsSyncPath(0, 0);
            CdArchive_UpdateRead();
            game_frame_counter++;
            if (player_render_work.overlay_timer != 0) {
                player_render_work.overlay_timer--;
            }
            game_work_state.play_time_frames++;
            pad_buttons_pressed = ~(s32)pad_buttons_held.raw;
            pad_debug_buttons_pressed = ~pad_debug_buttons_held;
            game_work_state.hud_status_prev = game_work_state.hud_status_cur;
        }

        Pad_SetRumble(0, 0, 0);
        exit_mode = game_work_state.cam_anchor_flag_b;
        if (exit_mode == MAIN_CAM_MODE_TRANS && save_camera_anchor.active_flag == MAIN_STAGE_ENDING) {
            skip_intro_flag = 0;
            item_unload_all_audio();
            stage_control = NULL;
            Movie_PlayEndingStaff();
            reload_phase = MAIN_PHASE_TITLE;
        } else if (exit_mode == MAIN_CAM_MODE_TITLE) {
            skip_intro_flag = 1;
            shockwave_clear_all();
            item_unload_all_audio();
            stage_control = NULL;
            reload_phase = MAIN_PHASE_TITLE;
        } else {
            if (exit_mode != MAIN_CAM_MODE_RELOAD) {
                core_w44_d_sync_slot_transforms();
            }
            game_loop_c_clear_effect_slots();
            stage_clear_effect_slots();
            shockwave_clear_all();
            if (exit_mode == MAIN_CAM_MODE_TRANS || exit_mode == MAIN_CAM_MODE_RELOAD) {
                game_work_state.cam_anchor_flag_b = MAIN_CAM_MODE_GAME;
                reload_phase = MAIN_PHASE_LOAD_STAGE;
            } else {
                reload_phase = MAIN_PHASE_RESET_CAMERA;
            }
            item_unload_all_audio();
            stage_control = NULL;
            if (exit_mode == MAIN_CAM_MODE_RELOAD) {
                core_w44_b_init_stage_resources();
            }
        }
    }
}

void core_step_frame_timers(void) {
    u16 active_count;
    u16 slot_idx;
    s32 idx;

    player_render_work.slot_flag_161 = 0;
    player_render_work.slot_idx_160 = 0xFF;
    game_work_state.prev_state_282 = game_work_state.cur_state_28C;
    game_work_state.cur_state_28C = 0;
    game_work_state.frame_reset_flag = 0;
    player_render_work.frame_flag_f8 = 0;

    active_count = stage_control->active_slots;
    for (slot_idx = 0; slot_idx < active_count; slot_idx++) {
        active_actor_slots[slot_idx].clear_63 = 0;
        active_actor_slots[slot_idx].clear_62 = 0;
        active_actor_slots[slot_idx].clear_61 = 0;
        active_actor_slots[slot_idx].clear_60 = 0;
        active_actor_slots[slot_idx].clear_66 = 0;
        active_actor_slots[slot_idx].clear_68 = 0;
    }

    if (game_work_state.clock_pause_b == 0) {
        for (idx = 0; idx < 8; idx++) {
            if (game_work_state.cooldown_timers[idx] != 0) {
                game_work_state.cooldown_timers[idx]--;
            }
        }
        for (idx = 0; idx < 4; idx++) {
            if (player_render_work.aura_timers[idx] != 0) {
                player_render_work.aura_timers[idx]--;
                if (player_render_work.aura_timers[idx] < 0) {
                    player_render_work.aura_timers[idx] = 0;
                }
                if (idx == 1 && player_render_work.aura_timers[idx] == 0) {
                    game_loop_d_sync_actor_camera();
                }
            }
        }
    }

    if (game_work_state.cooldown_timers[3] != 0) {
        for (idx = 0; idx < 8; idx++) {
            game_work_state.elem_effective_val[idx] = (game_work_state.elem_base_val[idx] * 7) / 10;
        }
    } else {
        for (idx = 0; idx < 8; idx++) {
            game_work_state.elem_effective_val[idx] = game_work_state.elem_base_val[idx];
        }
    }
}

void core_init_display_and_matrices(void) {
    u64 clear_rgbaq = ((u64)0x8000 << 17);

    sceGsSetDefDBuff(&game_dbuff, 0, 0x280, 0xE0, 3, 0x30, 1);
    sceVu0ViewScreenMatrix(screen_view_matrix[0], 512.0f, 1.0f, 0.5f, 2048.0f, 2048.0f, 0.0f,
                           16777215.0f, 1.0f, 65536.0f);
    sceVu0ViewScreenMatrix(hud_view_matrix[0], 512.0f, 0.04f, 0.02f, 2048.0f, 2048.0f, 0.0f,
                           16777215.0f, 1.0f, 65536.0f);
    sceVu0CopyMatrix(view_proj_matrix_a, identity_matrix);
    sceVu0CopyMatrix(view_proj_matrix_b, identity_matrix);

    context1_buffer_half = 0;
    display_context_state = 0;
    Vu1_UploadMicroprograms();
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff.clear0.rgbaq = clear_rgbaq;

    sceGsSetDefDBuff(&game_dbuff_context2, 0, 0x280, 0xE0, 3, 0x30, 1);
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.prim |= 0x200;
    game_dbuff_context2.clear1.prim |= 0x200;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.draw1.frame_addr = 0x4D;
    game_dbuff_context2.draw1.zbuf_addr = 0x4F;
    game_dbuff_context2.draw1.xyoffset_addr = 0x19;
    game_dbuff_context2.draw1.scissor_addr = 0x41;
    game_dbuff_context2.clear1.test_1r_addr = 0x48;
    game_dbuff_context2.draw0.frame_addr = 0x4D;
    game_dbuff_context2.draw0.zbuf_addr = 0x4F;
    game_dbuff_context2.draw0.xyoffset_addr = 0x19;
    game_dbuff_context2.draw0.scissor_addr = 0x41;
    game_dbuff_context2.draw0.test_addr = 0x48;
    game_dbuff_context2.clear0.test_1_addr = 0x48;
    game_dbuff_context2.clear0.test_1r_addr = 0x48;
    game_dbuff_context2.draw1.test_addr = 0x48;
    game_dbuff_context2.clear1.test_1_addr = 0x48;
    context2_buffer_half = 0;
}

void Memory_ResetArenas(void) {
    u8 *cursor;

    cursor = memory_pool_storage + memory_arena_main_offset;
    memory_arena_work.primary_base = cursor;
    memory_arena_work.primary_cursor = cursor;
    cursor += memory_arena_primary_size;
    memory_arena_work.mid_base = cursor;
    cursor += memory_arena_mid_size;
    memory_sub_pool_ptr = memory_pool_storage + memory_arena_sub_offset;
    memory_arena_work.tail_cursor = cursor;
    memory_stage_pool_base = memory_pool_storage;
    memory_pool_cursor_base = memory_pool_storage;
    memory_arena = &memory_arena_work;
    memory_arena_work.tail_base = cursor;
}
