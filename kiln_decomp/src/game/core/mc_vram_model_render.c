/* Memory card save polling, VRAM debug page viewer, and VU0/SPR model strip rendering. */
#include "common.h"
#include "core/mc_vram_model_render.h"
#include "core/display.h"
#include "core/game.h"
#include "debug/text_log.h"
#include "eeregs.h"
#include "input/pad.h"
#include "input/pad_poll.h"
#include "math/vu0.h"
#include "save/save_card_unformat_movie.h"
#include "ui/ui_ops.h"
#include <stdint.h>

s32 core_wait_mc_save_poll(void) {
    s32 frame_count = 0;

    McSave_InitWork(0, 0);
    for (;;) {
        Display_SwapBuffers();
        Pad_Update();
        input_poll_pad_and_rumble();
        pad_buttons_held.parts.low = pad_report.held;
        pad_debug_buttons_held = pad_debug_report_held;
        FlushCache(0);
        effect_draw_menu_cursor(0x21C, 0xB2, 1);
        if (save_mc_poll_unformat() == -1) {
            return 1;
        }
        frame_count += 1;
        Sound_StepAndPollBgm();
        FlushCache(0);
        while ((*D2_CHCR & D_CHCR_STR) != 0) {
        }
        sceGsSyncPath(0, 0);
        TextLog_Flush();
        mc_save_work.frame_counter = frame_count;
        pad_buttons_pressed = ~(s32)pad_buttons_held.raw;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
    }
}

void core_debug_vram_tbp_viewer(void) {
    s32 saved_fbp0;
    s32 saved_fbp1;
    s32 frame_count = 0;
    u16 buttons_held = 0;
    u16 prev_released = 0;

    saved_fbp0 = (s32)(game_dbuff.disp[0].dispfb & 0x1FF);
    saved_fbp1 = (s32)(game_dbuff.disp[1].dispfb & 0x1FF);
    sceGsSetDefDBuff(&game_dbuff, 0, 0x200, 0xE0, 3, 0x30, 1);

    for (;;) {
        s64 fbp;

        printf("tbp:%d\n", debug_vram_tbp << 5);
        Display_SwapMainBuffer();
        Pad_Update();
        input_poll_pad_and_rumble();
        buttons_held = pad_report.held;
        if ((buttons_held & PAD_UP) && (prev_released & PAD_UP)) {
            debug_vram_tbp -= 8;
            if (debug_vram_tbp < 0) {
                debug_vram_tbp = 0;
            }
        }
        if ((buttons_held & PAD_DOWN) && (prev_released & PAD_DOWN)) {
            debug_vram_tbp += 8;
        }
        frame_count += 1;
        if (buttons_held & PAD_CIRCLE) {
            break;
        }
        prev_released = (u16)(~buttons_held);
        fbp = (s64)((u32)debug_vram_tbp & 0x1FF);
        game_dbuff.disp[0].dispfb = (game_dbuff.disp[0].dispfb & ~(s64)0x1FF) | fbp;
        game_dbuff.disp[1].dispfb = (game_dbuff.disp[1].dispfb & ~(s64)0x1FF) | fbp;
    }

    if (frame_count & 1) {
        Display_SwapMainBuffer();
    }
    sceGsSetDefDBuff(&game_dbuff, 0, 0x280, 0xE0, 3, 0x30, 1);
    game_dbuff.disp[1].dispfb = (game_dbuff.disp[1].dispfb & ~(s64)0x1FF) | saved_fbp1;
    game_dbuff.disp[0].dispfb = (game_dbuff.disp[0].dispfb & ~(s64)0x1FF) | saved_fbp0;
    game_dbuff_context2.disp[1].dispfb = (game_dbuff_context2.disp[1].dispfb & ~(s64)0x1FF) | saved_fbp1;
    game_dbuff_context2.disp[0].dispfb = (game_dbuff_context2.disp[0].dispfb & ~(s64)0x1FF) | saved_fbp0;
    sceGsSyncPath(0, 0);
    Display_SwapBuffers();
}

void core_render_model_spr_strips(ModelInstance *model, s32 build_instance_mat) {
    ModelRenderScratchpad *spr = MC_VRAM_RENDER_SPR;
    sceVu0FVECTOR base_color;
    s32 need_gs_sync = 1;
    s32 part_idx;
    s32 i;

    base_color[0] = model_default_vertex_color[0];
    base_color[1] = model_default_vertex_color[1];
    base_color[2] = model_default_vertex_color[2];
    base_color[3] = model_default_vertex_color[3];

    if (build_instance_mat != 0) {
        ModelXform_BuildInstanceMatrix(model);
    }

    for (i = 0; i < (s32)model->part_count; i++) {
        ModelXform_BuildPartMatrix(model, &model->part_nodes[i], model->part_nodes[i].mat);
    }

    if (model->render_flags & 1) {
        for (i = 0; i < (s32)model->part_count; i++) {
            core_propagate_part_matrix(&model->part_nodes[i]);
        }
    }

    for (i = 0; i < (s32)model->part_count; i++) {
        Matrix_Multiply(model->part_nodes[i].mat, model->world_mat, model->part_nodes[i].mat);
    }

    game_loop_a_set_spr_gif_tag();

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelRenderVec4i *proj_vert;
        ModelRenderVec4i *lit_color;
        Uint128 *src_vert;
        Uint128 *src_norm;
        s32 tri_groups;
        s32 rem_count;
        s32 strip_idx;
        s32 strip_count;
        u32 buf_start;
        s32 qwc;
        u16 part_def_idx;

        if (model->render_flags & 1) {
            ModelAnimState *anim = model->anim;
            part_def_idx = anim->tracks[anim->active_slot][part_idx].part_index;
            if (part_def_idx == 0xFFFF) {
                continue;
            }
        } else {
            part_def_idx = (u16)part_idx;
        }

        spr->cur_part_def = &model->part_defs[part_def_idx];
        Matrix_Multiply(spr->mvp_mat, world_view_matrix, model->part_nodes[part_idx].mat);
        Matrix_Multiply(spr->light_mat, model_light_dir_matrix, model->part_nodes[part_idx].mat);
        Vu0_LoadMatrix(spr->mvp_mat);
        Vu0_LoadLightDirections(spr->light_mat);
        Vu0_LoadLightColors(entity_color_matrix);

        spr->vert_count = spr->cur_part_def->vert_count;
        spr->norm_count = spr->cur_part_def->norm_count;

        proj_vert = model_proj_vert_buf;
        src_vert = (Uint128 *)spr->cur_part_def->verts;
        tri_groups = spr->vert_count / 3;
        for (i = 0; i < tri_groups; i++) {
            Vu0_ProjectToScreen3(&proj_vert[0], &proj_vert[1], &proj_vert[2],
                                 &src_vert[0], &src_vert[1], &src_vert[2]);
            for (rem_count = 0; rem_count < 3; rem_count++) {
                if ((u32)proj_vert[rem_count].words[2] > 0xFFFFFFU ||
                    ((proj_vert[rem_count].words[0] | proj_vert[rem_count].words[1]) & 0xFFFF0000) != 0) {
                    proj_vert[rem_count].words[3] |= 0x8000;
                }
            }
            proj_vert += 3;
            src_vert += 3;
        }

        rem_count = spr->vert_count % 3;
        for (i = 0; i < rem_count; i++) {
            Vu0_ProjectToScreen(proj_vert, src_vert);
            if ((u32)proj_vert->words[2] > 0xFFFFFFU ||
                ((proj_vert->words[0] | proj_vert->words[1]) & 0xFFFF0000) != 0) {
                proj_vert->words[3] |= 0x8000;
            }
            proj_vert += 1;
            src_vert += 1;
        }

        lit_color = model_lit_color_buf;
        src_norm = (Uint128 *)spr->cur_part_def->norms;
        tri_groups = spr->norm_count / 3;
        for (i = 0; i < tri_groups; i++) {
            Vu0_LightColor3(&lit_color[0], &lit_color[1], &lit_color[2],
                            &src_norm[0], &src_norm[1], &src_norm[2],
                            base_color, base_color, base_color);
            lit_color += 3;
            src_norm += 3;
        }

        rem_count = spr->norm_count % 3;
        for (i = 0; i < rem_count; i++) {
            Vu0_LightColor(lit_color, src_norm, base_color);
            lit_color += 1;
            src_norm += 1;
        }

        spr->strip_ptr = (u8 *)spr->cur_part_def->strips;
        strip_count = (s32)spr->cur_part_def->strip_count;
        for (strip_idx = 0; strip_idx < strip_count; strip_idx++) {
            ModelRenderStripHeader *strip_header = (ModelRenderStripHeader *)spr->strip_ptr;
            s32 strip_vert_count = (s32)strip_header->vert_count;
            u32 dst_buf_addr = spr_dma_buffers[display_context_state];
            s32 adc_mask = 0;
            s32 vert_idx;

            spr->gif_tag.words[0] = (u32)(strip_vert_count | 0x8000);
            spr->gif_tag.words[1] = (((u32)(strip_header->prim_flags & 0x7FF) << 15) | 0x20004000U) & 0xFFE7FFFFU;
            spr->spr_cursor_addr = dst_buf_addr;
            spr->strip_cursor = (u8 *)(strip_header + 1);
            *(Uint128 *)(uintptr_t)dst_buf_addr = spr->gif_tag.qword;
            spr->spr_cursor_addr += 0x10;

            for (vert_idx = 0; vert_idx < strip_vert_count; vert_idx++) {
                ModelRenderGifVertex *gif_vert = (ModelRenderGifVertex *)(uintptr_t)spr->spr_cursor_addr;
                ModelRenderStripVertex *strip_vert = (ModelRenderStripVertex *)spr->strip_cursor;

                gif_vert->xyzf = model_proj_vert_buf[strip_vert->vert_index];
                adc_mask = ((adc_mask << 1) & 7) |
                           ((model_proj_vert_buf[strip_vert->vert_index].words[3] & 0x8000) >> 15);
                if (adc_mask != 0) {
                    gif_vert->xyzf.words[3] |= 0x8000;
                }
                gif_vert->rgba = model_lit_color_buf[strip_vert->norm_index];
                gif_vert->rgba.words[3] = 0x80;
                spr->spr_cursor_addr += sizeof(ModelRenderGifVertex);
                spr->strip_cursor += sizeof(ModelRenderStripVertex);
            }

            spr->strip_ptr = spr->strip_cursor;
            if (need_gs_sync != 0) {
                need_gs_sync = 0;
                sceGsSyncPath(0, 0);
            }

            buf_start = spr_dma_buffers[display_context_state];
            qwc = (s32)(spr->spr_cursor_addr - buf_start) >> 4;
            if (qwc != 0) {
                GifDma_SendSprChain(buf_start, (u32)qwc);
                display_context_state = (display_context_state == 0);
                spr->spr_cursor_addr = spr_dma_buffers[display_context_state];
            }
        }

        buf_start = spr_dma_buffers[display_context_state];
        qwc = (s32)(spr->spr_cursor_addr - buf_start) >> 4;
        if (qwc != 0) {
            GifDma_SendSprChain(buf_start, (u32)qwc);
            display_context_state = (display_context_state == 0);
            spr->spr_cursor_addr = spr_dma_buffers[display_context_state];
        }
    }
}
