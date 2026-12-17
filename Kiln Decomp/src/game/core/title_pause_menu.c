/* Core arena reconfiguration, pause/title menu loops, and CD archive loading screen. */
#include "common.h"
#include "core/title_pause_menu.h"
#include "eeregs.h"

static void core_sync_pad_buttons(s32 update_debug) {
    pad_buttons_pressed = ~(s32)pad_buttons_held.raw;
    if (update_debug != 0) {
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
    }
    pad_buttons_held.parts.low = pad_report.held;
    if (update_debug != 0) {
        pad_debug_buttons_held = pad_debug_report_held;
    }
}

static void core_wait_dma_and_gif_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static void core_set_dbuff_clear_color(u64 clear_rgbaq) {
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
}

static s32 core_calc_pulse_alpha(s32 frame_counter) {
    s32 phase = frame_counter % 32;

    if (phase < 17) {
        return phase * 8;
    }
    return ((16 - phase) * 8) + 0x80;
}

static void core_draw_mc_space_prompt(s32 has_card, s32 prompt_choice) {
    if (!has_card) {
        if (prompt_choice == 0) {
            McSave_DrawColoredPromptBox((const s8 *)"Can't save without MEMORY CARD(PS2).", 0x64, 0x18);
            item_act_g_draw_element_icon(1, 0xDC, 0x8C, 0xFFFFFC, 0x80, 0x80);
            item_draw_font_text_blend(0xFA, 0x8C, title_mc_ok_text);
            item_act_g_draw_element_icon(0, 0x12C, 0x8C, 0xFFFFFC, 0x80, 0x80);
            item_draw_font_text_blend(0x14A, 0x8C, "Re-check");
        }
    } else if (prompt_choice == 0) {
        ui_draw_prompt_box(0x50, 0x64, 0xFFFFFA, 0x1A4, 0xC, 0xFF);
        item_draw_font_text_blend(0x6C, 0x6E, "Not enough space for save.");
        item_draw_font_text_blend(0xCC, 0x7A, "Min. 100KB needed.");
        item_act_g_draw_element_icon(0, 0xDC, 0xA0, 0xFFFFFC, 0x80, 0x80);
        item_draw_font_text_blend(0xFA, 0xA0, title_mc_ok_text);
        item_act_g_draw_element_icon(1, 0x12C, 0xA0, 0xFFFFFC, 0x80, 0x80);
        item_draw_font_text_blend(0x14A, 0xA0, "Re-check");
    }
}

void Memory_ConfigureArenas(s32 reset_defaults) {
    u8 *cursor;

    memory_arena = &memory_arena_work;
    if (reset_defaults == 1) {
        memory_arena_main_offset = MEMORY_ARENA_MAIN_OFFSET;
        memory_arena_primary_size = MEMORY_ARENA_PRIMARY_SIZE;
        memory_arena_mid_size = MEMORY_ARENA_MID_SIZE;
        memory_arena_tail_size = MEMORY_ARENA_TAIL_SIZE;
    }

    cursor = memory_pool_storage + memory_arena_main_offset;
    memory_arena_work.primary_cursor = cursor;
    memory_arena_work.primary_base = cursor;
    Memory_ZeroWords(cursor, (s32)(memory_arena_primary_size >> 2));

    cursor += memory_arena_primary_size;
    memory_arena->mid_base = cursor;
    cursor += memory_arena_mid_size;
    memory_arena->tail_cursor = cursor;
    memory_arena->tail_base = cursor;
    Memory_ZeroWords(cursor, (s32)(memory_arena_tail_size >> 2));
}

s32 core_run_pause_menu(s32 mode) {
    s32 frame_count = 0;
    s32 saved_fbp1 = (s32)(game_dbuff.disp[1].dispfb & 0x1FF);
    s32 saved_fbp0 = (s32)(game_dbuff.disp[0].dispfb & 0x1FF);
    s32 exit_code;

    Vram_SaveTexturePages();
    Memory_ZeroWords(menu_state_work_buf, 0x10);
    ring_open_menu(mode, ring_pause_menu_buf);

    for (;;) {
        s32 menu_status;

        frame_count++;
        Display_SwapMainBuffer();
        Pad_Update();
        input_poll_pad_and_rumble();
        pad_buttons_held.parts.low = pad_report.held;
        core_w44_b_draw_menu_overlay();
        sceGsSyncPath(0, 0);
        CdArchive_UpdateRead();

        menu_status = ring_step_menu();
        if (menu_status == -1) {
            exit_code = -1;
            break;
        }
        if (menu_status == TITLE_MENU_PAUSE_EXIT_LOAD) {
            exit_code = TITLE_MENU_PAUSE_EXIT_LOAD;
            break;
        }

        if (player_render_work.overlay_timer != 0) {
            player_render_work.overlay_timer--;
        }
        pad_buttons_pressed = ~(s32)pad_buttons_held.raw;
        TextLog_Flush();
    }

    if ((frame_count & 1) != 0) {
        Display_SwapMainBuffer();
    }

    game_dbuff_context2.disp[1].dispfb = (game_dbuff_context2.disp[1].dispfb & (s64)~0x1FF) | saved_fbp1;
    game_dbuff.disp[1].dispfb = (game_dbuff.disp[1].dispfb & (s64)~0x1FF) | saved_fbp1;
    game_dbuff.disp[0].dispfb = (game_dbuff.disp[0].dispfb & (s64)~0x1FF) | saved_fbp0;
    game_dbuff_context2.disp[0].dispfb = (game_dbuff_context2.disp[0].dispfb & (s64)~0x1FF) | saved_fbp0;
    Vram_RestoreTexturePages();
    sceGsSyncPath(0, 0);
    return exit_code;
}

static void core_run_title_logo_sequence(s32 *demo_toggle) {
    sceGsLoadImage load_img;
    s32 sprite_color[4];
    SpriteVertex sprite_verts[2];
    f32 sprite_uv[4];
    s32 next_demo_toggle;
    s32 frame_counter;

    Movie_PlayFile((const s8 *)"AGETEC.PSS", (u32)(uintptr_t)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    Sound_ResetSpuAndReinit();
    core_set_dbuff_clear_color((u64)0x8000 << 17);
    gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);

    frame_counter = 0;
    next_demo_toggle = (*demo_toggle == 0);

    for (;;) {
        s32 fade_in_phase = (frame_counter < 0x3D);
        s32 slice;

        Display_SwapBuffers();
        Pad_Update();
        input_poll_pad_and_rumble();
        core_sync_pad_buttons(1);
        FlushCache(0);

        sceGsSetDefLoadImage(&load_img, 0x3B40, 1, 0, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, tex_preload_limit + 0x280050);
        core_wait_dma_and_gif_idle();

        for (slice = 0; slice < 8; slice++) {
            s32 strip_y = slice * 0x20;
            s32 alpha;

            sceGsSetDefLoadImage(&load_img, 0x1A40, 0x10, 0x13, 0, 0, 0x400, 0x40);
            FlushCache(0);
            sceGsExecLoadImage(&load_img, tex_preload_limit + ((slice << 16) + 0x200050));
            core_wait_dma_and_gif_idle();

            sprite_color[0] = 0x80;
            sprite_color[1] = 0x80;
            sprite_color[2] = 0x80;
            if (fade_in_phase) {
                alpha = (frame_counter << 7) / 60;
            } else if (frame_counter >= 0xD3) {
                alpha = ((TITLE_MENU_LOGO_FRAMES - frame_counter) << 7) / 60;
            } else {
                alpha = 0x80;
            }
            sprite_color[3] = alpha;

            sprite_verts[0].pos_x = 0x6C00;
            sprite_verts[0].pos_y = (strip_y + 0x790) * 0x10;
            sprite_verts[0].pos_z = 0x10;
            sprite_verts[0].pad = 0;
            sprite_verts[1].pos_x = 0x9400;
            sprite_verts[1].pos_y = (strip_y + 0x7B0) * 0x10;
            sprite_verts[1].pos_z = 0xF42400;
            sprite_verts[1].pad = 0;

            sprite_uv[0] = 0.0f;
            sprite_uv[1] = 0.008f;
            sprite_uv[2] = 0.625f;
            sprite_uv[3] = 1.0f;

            gfx_draw_textured_sprite(sprite_color, sprite_verts, 0x80076805A9341A40ULL, sprite_uv, 0x302B4000U);
            sceGsSyncPath(0, 0);
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while ((*D2_CHCR & D_CHCR_STR) != 0) {
        }
        sceGsSyncPath(0, 0);

        if ((pad_buttons_held.raw & (PAD_CROSS | PAD_START)) != 0 &&
            (pad_buttons_pressed & (PAD_CROSS | PAD_START)) == (PAD_CROSS | PAD_START)) {
            break;
        }
        if (frame_counter >= TITLE_MENU_LOGO_FRAMES) {
            break;
        }
        frame_counter++;
    }

    if (*demo_toggle == 0) {
        Movie_PlayFile((const s8 *)"EROPEN.PSS", (u32)(uintptr_t)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    } else {
        Movie_PlayFile((const s8 *)"ERDEMO.PSS", (u32)(uintptr_t)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    }
    *demo_toggle = next_demo_toggle;
    Sound_ResetSpuAndReinit();
}

static void core_draw_title_button_sprite(sceGsLoadImage *load_img, s32 image_offset, s32 clut_offset, s32 top_y,
                                          s32 bottom_y, s32 alpha) {
    s32 sprite_color[4];
    SpriteVertex sprite_verts[2];
    f32 sprite_uv[4];

    sceGsSetDefLoadImage(load_img, 0x1A40, 4, 0x13, 0, 0, 0x100, 0x40);
    FlushCache(0);
    sceGsExecLoadImage(load_img, memory_main_pool_addr + image_offset);
    core_wait_dma_and_gif_idle();

    sceGsSetDefLoadImage(load_img, 0x3B40, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(load_img, memory_main_pool_addr + clut_offset);
    core_wait_dma_and_gif_idle();

    sprite_color[0] = 0x80;
    sprite_color[1] = 0x80;
    sprite_color[2] = 0x80;
    sprite_color[3] = alpha;

    sprite_verts[0].pos_x = 0x77E0;
    sprite_verts[0].pos_y = top_y;
    sprite_verts[0].pos_z = 0x10;
    sprite_verts[0].pad = 0;
    sprite_verts[1].pos_x = 0x87E0;
    sprite_verts[1].pos_y = bottom_y;
    sprite_verts[1].pos_z = 0xF427E8;
    sprite_verts[1].pad = 0;

    sprite_uv[0] = 0.0f;
    sprite_uv[1] = 0.0f;
    sprite_uv[2] = 1.0f;
    sprite_uv[3] = 1.0f;

    Texture_SendTexFlush();
    sceGsSyncPath(0, 0);
    core_draw_tex_sprite_ctx1(sprite_color, sprite_verts, 0x20076805A1311A40ULL, sprite_uv, 0x302B4000U);
    sceGsSyncPath(0, 0);
}

static void core_draw_title_iris_fade(s32 outer_fade, s32 inner_fade) {
    s32 tri_colors[3][4];
    SpriteVertex tri_verts[3];
    f32 tri_uv[3][4];
    s32 row;
    s32 col;
    u64 unused_tex0 = 0;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 4; col++) {
            tri_uv[row][col] = 0.0f;
        }
    }

    gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);
    sceGsSyncPath(0, 0);

    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            if (row == 0) {
                tri_verts[0].pos_x = 0x6C00;
                tri_verts[0].pos_y = 0x7900;
            } else {
                tri_verts[0].pos_x = 0x9400;
                tri_verts[0].pos_y = 0x8700;
            }
            tri_verts[0].pos_z = 0xFFFFFF;
            tri_verts[0].pad = 0;

            if (col == 0) {
                tri_verts[1].pos_x = 0x9400;
                tri_verts[1].pos_y = 0x7900;
            } else {
                tri_verts[1].pos_x = 0x6C00;
                tri_verts[1].pos_y = 0x8700;
            }
            tri_verts[1].pos_z = 0xFFFFFF;
            tri_verts[1].pad = 0;

            tri_verts[2].pos_x = 0x8000;
            tri_verts[2].pos_y = 0x8000;
            tri_verts[2].pos_z = 0xFFFFFF;
            tri_verts[2].pad = 0;

            tri_colors[0][0] = inner_fade;
            tri_colors[0][1] = inner_fade;
            tri_colors[0][2] = inner_fade;
            tri_colors[0][3] = 0x80;
            tri_colors[1][0] = inner_fade;
            tri_colors[1][1] = inner_fade;
            tri_colors[1][2] = inner_fade;
            tri_colors[1][3] = 0x80;
            tri_colors[2][0] = outer_fade;
            tri_colors[2][1] = outer_fade;
            tri_colors[2][2] = outer_fade;
            tri_colors[2][3] = 0x80;

            gfx_draw_textured_tri_spr(&tri_colors[0][0], tri_verts, unused_tex0, &tri_uv[0][0], 0x3025C000U);
        }
    }
    sceGsSyncPath(0, 0);
}

s32 core_run_title_menu(s32 skip_intro) {
    sceGsLoadImage load_img;
    s32 sprite_color[4];
    SpriteVertex sprite_verts[2];
    f32 sprite_uv[4];
    s32 menu_cursor = 0;
    s32 demo_toggle = 0;
    s32 play_intro = (skip_intro == 0);
    s32 confirmed_choice = 0;
    s32 prompt_choice;

    for (;;) {
        s32 frame_counter = 0;
        s32 fade_state = 5;
        s32 fade_timer = 0;
        s32 confirm_started = 0;
        s32 prev_has_card = 0;
        s32 fade_finished_exit = 0;

        if (play_intro) {
            core_run_title_logo_sequence(&demo_toggle);
        }
        play_intro = 1;

        GsState_SetFogColor(0, 0, 0);
        core_set_dbuff_clear_color((u64)0xC000 << 17);
        gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
        Memory_ZeroWords(&mc_save_work, 0x140);

        for (;;) {
            s32 has_card;
            s32 effective_cursor;
            s32 alpha_new;
            s32 alpha_load;
            s32 slice;

            Display_SwapBuffers();
            Pad_Update();
            input_poll_pad_and_rumble();
            core_sync_pad_buttons(1);
            FlushCache(0);
            ui_mc_save_poll_card_slots(&mc_save_work);

            has_card = (mc_save_work.slot_has_data[0] != 0 || mc_save_work.slot_has_data[1] != 0);
            if (has_card && prev_has_card == 0) {
                menu_cursor = 1;
            }

            if (!confirm_started) {
                if (has_card) {
                    if ((pad_buttons_held.raw & PAD_UP) != 0 && (pad_buttons_pressed & PAD_UP) != 0) {
                        menu_cursor = 0;
                    }
                    if ((pad_buttons_held.raw & PAD_DOWN) != 0 && (pad_buttons_pressed & PAD_DOWN) != 0 &&
                        menu_cursor == 0) {
                        menu_cursor = 1;
                    }
                }
                if ((pad_buttons_held.raw & PAD_CROSS) != 0 && (pad_buttons_pressed & PAD_CROSS) != 0) {
                    fade_state = 4;
                    fade_timer = 0;
                    confirm_started = 1;
                    confirmed_choice = menu_cursor;
                }
                if ((pad_buttons_held.raw & PAD_START) != 0 && (pad_buttons_pressed & PAD_START) != 0) {
                    fade_state = 4;
                    fade_timer = 0;
                    confirm_started = 1;
                    confirmed_choice = menu_cursor;
                }
            }

            effective_cursor = has_card ? menu_cursor : 0;
            if (fade_state == 0) {
                fade_timer = 0;
            }

            if (fade_state != 6) {
                for (slice = 0; slice < 8; slice++) {
                    s32 strip_y = slice * 0x20;

                    sceGsSetDefLoadImage(&load_img, 0x1A40, 0x10, 0, 0, 0, 0x400, 0x40);
                    FlushCache(0);
                    sceGsExecLoadImage(&load_img, tex_preload_limit + (slice << 18));
                    core_wait_dma_and_gif_idle();

                    sprite_color[0] = 0x80;
                    sprite_color[1] = 0x80;
                    sprite_color[2] = 0x80;
                    sprite_color[3] = 0x80;

                    sprite_verts[0].pos_x = 0x6C00;
                    sprite_verts[0].pos_y = (strip_y + 0x790) * 0x10;
                    sprite_verts[0].pos_z = 0x10;
                    sprite_verts[0].pad = 0;
                    sprite_verts[1].pos_x = 0x9400;
                    sprite_verts[1].pos_y = (strip_y + 0x7B0) * 0x10;
                    sprite_verts[1].pos_z = 0xF42400;
                    sprite_verts[1].pad = 0;

                    sprite_uv[0] = 0.0f;
                    sprite_uv[1] = 0.008f;
                    sprite_uv[2] = 0.625f;
                    sprite_uv[3] = 1.0f;

                    gfx_draw_textured_sprite(sprite_color, sprite_verts, 0x8007F405A8041A40ULL, sprite_uv, 0x300B4000U);
                    sceGsSyncPath(0, 0);
                }
            }

            menu_cursor = effective_cursor;
            if (effective_cursor != 0) {
                alpha_new = 0x80;
                alpha_load = core_calc_pulse_alpha(frame_counter);
            } else {
                alpha_new = core_calc_pulse_alpha(frame_counter);
                alpha_load = 0x80;
            }

            if (fade_state != 6) {
                if (confirm_started) {
                    alpha_new = 0;
                    if (confirmed_choice == 0) {
                        alpha_new = 0x80;
                        alpha_load = 0;
                    } else {
                        alpha_load = 0x80;
                    }
                }
                gfx_set_gs_alpha(2, 0, 0, 1, 0, 1);
                core_draw_title_button_sprite(&load_img, 0x100070, 0x104070, 0x8300, 0x8400, has_card ? alpha_load : 0);
                core_draw_title_button_sprite(&load_img, 0x104490, 0x108490, 0x8200, 0x8300, alpha_new);
            }

            if (fade_state == 4) {
                s32 outer_fade;
                s32 inner_fade;

                fade_timer += 8;
                outer_fade = (fade_timer > 0) ? fade_timer : 0;
                inner_fade = (fade_timer - 0xFF > 0) ? (fade_timer - 0xFF) : 0;
                if (outer_fade >= 0xFF) {
                    outer_fade = 0xFF;
                }
                if (inner_fade >= 0xFF) {
                    fade_timer = 0;
                    fade_state = 6;
                    inner_fade = 0xFF;
                }
                core_draw_title_iris_fade(outer_fade, inner_fade);
            } else if (fade_state == 5) {
                s32 fade_rgb;

                gfx_set_gs_alpha(0, 2, 0, 1, 0x80, 2);
                fade_timer += 4;
                if (fade_timer >= 0xFF) {
                    fade_state = 0;
                    fade_timer = 0xFF;
                }
                fade_rgb = 0xFF - fade_timer;
                Sprite_DrawFullscreenQuad(fade_rgb, fade_rgb, fade_rgb, 0x80);
                sceGsSyncPath(0, 0);
            } else if (fade_state == 6) {
                s32 fade_rgb;

                gfx_set_gs_alpha(0, 2, 0, 1, 0x80, 2);
                fade_timer += 4;
                if (fade_timer >= 0xFF) {
                    fade_finished_exit = confirm_started;
                    break;
                }
                fade_rgb = 0xFF - fade_timer;
                Sprite_DrawFullscreenQuad(fade_rgb, fade_rgb, fade_rgb, 0x80);
                sceGsSyncPath(0, 0);
            }

            Sound_StepAndPollBgm();
            FlushCache(0);
            while ((*D2_CHCR & D_CHCR_STR) != 0) {
            }
            sceGsSyncPath(0, 0);
            TextLog_Flush();

            prev_has_card = has_card;
            frame_counter++;
            if (frame_counter == TITLE_MENU_IDLE_TIMEOUT) {
                fade_timer = 0;
                fade_state = 4;
            }
        }

        if (fade_finished_exit) {
            break;
        }
    }

    if (confirmed_choice == 0) {
        do {
            s32 has_card;

            prompt_choice = 0;
            Memory_ZeroWords(&mc_save_work, 0x140);
            while ((s16)mc_save_work.op_seq < TITLE_MENU_MC_WAIT_STEPS) {
                ui_mc_save_poll_card_slots(&mc_save_work);
            }

            has_card = (mc_save_work.slot_has_data[0] != 0 || mc_save_work.slot_has_data[1] != 0);
            if (!has_card || (mc_save_work.card_free_kb[0] < TITLE_MENU_MC_MIN_FREE_KB &&
                              mc_save_work.card_free_kb[1] < TITLE_MENU_MC_MIN_FREE_KB)) {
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
                    core_draw_mc_space_prompt(has_card, prompt_choice);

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
    }

    sceMcSync(0, &mc_save_work.sync_cmd, &mc_save_work.sync_result);
    return confirmed_choice;
}

s32 core_wait_cd_archive_loading(void) {
    GsState_SetFogColor(0, 0, 0);
    core_set_dbuff_clear_color((u64)0xC000 << 17);
    sceGsSyncPath(0, 0);
    Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
    sceGsSyncPath(0, 0);

    for (;;) {
        Display_SwapBuffers();
        Pad_Update();
        input_poll_pad_and_rumble();
        core_sync_pad_buttons(1);
        FlushCache(0);
        Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
        sceGsSyncPath(0, 0);
        effect_draw_menu_cursor(0x214, 0xAA, 1);
        CdArchive_UpdateRead();
        if (cd_archive_state.last_completed != 0) {
            return 1;
        }
        Sound_StepAndPollBgm();
        FlushCache(0);
        while ((*D2_CHCR & D_CHCR_STR) != 0) {
        }
        sceGsSyncPath(0, 0);
    }
}
