/* Offscreen planar silhouette rendering, projective ground shadows, and OMD part matrix binding. */
#include "common.h"
#include "eeregs.h"
#include "core/display.h"
#include "gfx/draw_env.h"
#include "gfx/gfx_w29_h.h"
#include "gfx/gs.h"
#include "gfx/model_matrix.h"
#include "gfx/model_mesh_bind.h"
#include "gfx/offscreen_shadow.h"
#include "gfx/packet.h"
#include "gfx/spr_prim_draw.h"
#include "math/vu0.h"
#include <eekernel.h>
#include <libgraph.h>
#include <libvu0.h>
#include <stdint.h>

static void gfx_write_shadow_tex_setup(u8 **pkt_cursor, const GfxSprGifTag *tex_setup_tag) {
    GsAdPair *ad_pairs;

    *(GfxSprGifTag *)(*pkt_cursor) = *tex_setup_tag;
    *pkt_cursor += sizeof(GfxSprGifTag);
    ad_pairs = (GsAdPair *)(*pkt_cursor);
    ad_pairs[0].data = 0x60ULL;
    ad_pairs[0].reg = GS_REG_TEX1_1;
    ad_pairs[1].data = GFX_SHADOW_TEX0;
    ad_pairs[1].reg = GS_REG_TEX0_1;
    ad_pairs[2].data = 5ULL;
    ad_pairs[2].reg = GS_REG_CLAMP_1;
    *pkt_cursor += 3 * sizeof(GsAdPair);
}

static void gfx_project_shadow_part_vertices(GfxSprProjVertex *proj_dst, sceVu0FVECTOR *verts,
                                             s32 vert_count, sceVu0FMATRIX view_mat) {
    s32 i;

    for (i = 0; i < vert_count; i++) {
        sceVu0FVECTOR clip_pos;
        f32 inv_w;
        GfxSprProjVertex *proj = &proj_dst[i];

        Vector_ApplyMatrix(clip_pos, view_mat, verts[i]);
        inv_w = 1.0f / clip_pos[3];
        ring_pause_menu_buf[i][3] = inv_w;
        proj->screen_x = (s32)(clip_pos[0] * inv_w * 16.0f);
        proj->screen_y = (s32)(clip_pos[1] * inv_w * 16.0f);
        proj->screen_z = (u32)(s32)(clip_pos[2] * inv_w * 16.0f);
        proj->clip_flags = (u32)(s32)(clip_pos[3] * inv_w * 16.0f);

        if (proj->screen_z > 0xFFFFFFU ||
            (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
            proj->clip_flags |= 0x8000U;
        } else if ((s32)proj->clip_flags < 0) {
            proj->clip_flags = 0U;
        } else if ((s32)proj->clip_flags >= 0xFF1) {
            proj->clip_flags = 0xFF0U;
        }
    }
}

static void gfx_emit_shadow_strip(u8 **pkt_cursor, GfxSprStripHeader **strip_cursor,
                                  GfxSprProjVertex *proj_buf, const GfxShadowRgbaQuad *rgba,
                                  GfxSprGifTag *strip_tag) {
    GfxSprStripHeader *strip = *strip_cursor;
    u16 tri_vert_count = strip->vert_count;
    GfxSprStripVertex *strip_vert = (GfxSprStripVertex *)(strip + 1);
    s32 clip_shift = 0;

    strip_tag->word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
    *(GfxSprGifTag *)(*pkt_cursor) = *strip_tag;
    *pkt_cursor += sizeof(GfxSprGifTag);

    while (tri_vert_count != 0U) {
        u16 vert_idx = strip_vert->vert_index;
        GfxSprProjVertex *proj = &proj_buf[vert_idx];
        GfxSprTriVertex *out_vert = (GfxSprTriVertex *)(*pkt_cursor);

        out_vert->st_s = ring_pause_menu_buf[vert_idx][0];
        out_vert->st_t = ring_pause_menu_buf[vert_idx][1];
        out_vert->st_q = ring_pause_menu_buf[vert_idx][2];
        out_vert->st_pad = 0U;
        out_vert->rgba_r = rgba->red;
        out_vert->rgba_g = rgba->green;
        out_vert->rgba_b = rgba->blue;
        out_vert->rgba_a = rgba->alpha;
        out_vert->xyz_x = proj->screen_x;
        out_vert->xyz_y = proj->screen_y;
        out_vert->xyz_z = (s32)proj->screen_z;
        out_vert->xyz_f = (s32)proj->clip_flags;

        clip_shift = ((clip_shift << 1) & 7) | (s32)((proj->clip_flags & 0x8000U) >> 15);
        if (clip_shift != 0) {
            out_vert->xyz_f |= 0x8000;
        }

        tri_vert_count -= 1;
        strip_vert += 1;
        *pkt_cursor += sizeof(GfxSprTriVertex);
    }

    *strip_cursor = (GfxSprStripHeader *)strip_vert;
}

static void gfx_emit_offscreen_strip(u8 **pkt_cursor, GfxSprStripHeader **strip_cursor,
                                     GfxSprProjVertex *proj_buf, const GfxShadowRgbaQuad *rgba,
                                     GfxSprGifTag *strip_tag) {
    GfxSprStripHeader *strip = *strip_cursor;
    u16 tri_vert_count = strip->vert_count;
    GfxSprStripVertex *strip_vert = (GfxSprStripVertex *)(strip + 1);

    strip_tag->word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
    *(GfxSprGifTag *)(*pkt_cursor) = *strip_tag;
    *pkt_cursor += sizeof(GfxSprGifTag);

    while (tri_vert_count != 0U) {
        GfxSprProjVertex *proj = &proj_buf[strip_vert->vert_index];
        GfxSprFlatVertex *out_vert = (GfxSprFlatVertex *)(*pkt_cursor);

        out_vert->rgba_r = rgba->red;
        out_vert->rgba_g = rgba->green;
        out_vert->rgba_b = rgba->blue;
        out_vert->rgba_a = rgba->alpha;
        out_vert->xyz_x = proj->screen_x;
        out_vert->xyz_y = proj->screen_y;
        out_vert->xyz_z = (s32)proj->screen_z;
        out_vert->xyz_f = (s32)proj->clip_flags;

        tri_vert_count -= 1;
        strip_vert += 1;
        *pkt_cursor += sizeof(GfxSprFlatVertex);
    }

    *strip_cursor = (GfxSprStripHeader *)strip_vert;
}

void gfx_draw_projected_shadow(ModelInstance *ground_model, GfxShadowCasterActor *caster, f32 shadow_scale) {
    GfxShadowRgbaQuad shadow_rgba = gfx_shadow_proj_rgba;
    f32 max_dist = caster->radius + GFX_SHADOW_PROJ_DIST_PAD;
    f32 max_dist_sq = max_dist * max_dist;
    f32 inv_span = 1.0f / (shadow_scale * 100.0f);
    f32 half_span = shadow_scale * 50.0f;
    s32 first_part = 1;
    GfxSprGifTag strip_tag;
    GfxSprGifTag tex_setup_tag;
    sceVu0FMATRIX proj_mat;
    s32 part_idx;

    strip_tag.word0 = 0U;
    strip_tag.word1 = 0x302A4000U;
    strip_tag.word2 = 0x412U;
    strip_tag.word3 = 0U;

    tex_setup_tag.word0 = 0x8003U;
    tex_setup_tag.word1 = 0x10004000U;
    tex_setup_tag.word2 = 0xEU;
    tex_setup_tag.word3 = 0U;

    for (part_idx = 0; part_idx < (s32)ground_model->part_count; part_idx++) {
        sceVu0FMATRIX part_view_mat;
        sceVu0FMATRIX uv_mat;
        sceVu0FVECTOR delta;
        ModelPartDef *part_def;
        GfxSprProjVertex *proj_buf;
        sceVu0FVECTOR *src_verts;
        s32 vert_count;
        s32 large_mesh;
        s32 culled_count;
        s32 vert_idx;
        GfxSprStripHeader *strip;
        u16 strip_rem;
        u8 *base_ptr;
        u8 *pkt_cursor;

        sceVu0CopyMatrix(part_view_mat, ground_model->part_nodes[part_idx].mat);
        Vector_Subtract(delta, part_view_mat[3], caster->pos);
        if (max_dist_sq < (delta[0] * delta[0] + delta[2] * delta[2])) {
            continue;
        }

        if (first_part != 0) {
            f32 wrapped_yaw = WRAP_ANGLE(caster->model->yaw);

            first_part = 0;
            base_ptr = spr_dma_buffers[display_context_state];
            pkt_cursor = base_ptr;
            gfx_write_shadow_tex_setup(&pkt_cursor, &tex_setup_tag);
            GifDma_SendSprChain((u32)(uintptr_t)base_ptr, 4U);
            display_context_state = (display_context_state == 0);

            sceVu0RotMatrixY(proj_mat, identity_matrix, wrapped_yaw);
            sceVu0TransMatrix(proj_mat, proj_mat, caster->model->anchor_pos);
            Matrix_Multiply(proj_mat, caster->world_mat, proj_mat);
            sceVu0InversMatrix(proj_mat, proj_mat);
        }

        part_def = &ground_model->part_defs[part_idx];
        Matrix_Multiply(part_view_mat, world_view_matrix, part_view_mat);
        part_view_mat[3][2] += GFX_SHADOW_PROJ_Z_BIAS;
        vert_count = (s32)part_def->vert_count;
        large_mesh = (vert_count >= GFX_SHADOW_LARGE_MESH_VERTS);
        proj_buf = large_mesh ? model_proj_vert_buf : GFX_OFFSCREEN_SPR_PROJ_VERTS;
        src_verts = (sceVu0FVECTOR *)part_def->verts;

        Vu0_LoadMatrix(part_view_mat);
        gfx_project_shadow_part_vertices(proj_buf, src_verts, vert_count, part_view_mat);

        Matrix_Multiply(uv_mat, proj_mat, ground_model->part_nodes[part_idx].mat);
        Vu0_LoadMatrix(uv_mat);
        culled_count = 2;
        for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
            sceVu0FVECTOR local_pos;
            f32 inv_w;
            f32 s_raw;
            f32 t_raw;

            if ((proj_buf[vert_idx].clip_flags & 0x8000U) != 0U) {
                culled_count += 1;
                continue;
            }
            inv_w = ring_pause_menu_buf[vert_idx][3];
            Vector_ApplyMatrix(local_pos, uv_mat, src_verts[vert_idx]);
            s_raw = (local_pos[0] + half_span) * inv_span;
            t_raw = (local_pos[2] + half_span) * inv_span;
            if (s_raw < -1.0f || s_raw > 2.0f || t_raw < -1.0f || t_raw > 2.0f) {
                proj_buf[vert_idx].clip_flags |= 0x8000U;
                culled_count += 1;
            } else {
                ring_pause_menu_buf[vert_idx][0] = s_raw * inv_w;
                ring_pause_menu_buf[vert_idx][1] = t_raw * inv_w;
                ring_pause_menu_buf[vert_idx][2] = inv_w;
            }
        }

        if (culled_count >= vert_count) {
            continue;
        }

        strip = (GfxSprStripHeader *)part_def->strips;
        strip_rem = part_def->strip_count;
        base_ptr = spr_dma_buffers[display_context_state];
        pkt_cursor = base_ptr;
        if (large_mesh) {
            gfx_write_shadow_tex_setup(&pkt_cursor, &tex_setup_tag);
            while (strip_rem != 0U) {
                gfx_emit_shadow_strip(&pkt_cursor, &strip, proj_buf, &shadow_rgba, &strip_tag);
                GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)(pkt_cursor - base_ptr) >> 4);
                display_context_state = (display_context_state == 0);
                base_ptr = spr_dma_buffers[display_context_state];
                pkt_cursor = base_ptr;
                strip_rem -= 1;
            }
        } else {
            while (strip_rem != 0U) {
                gfx_emit_shadow_strip(&pkt_cursor, &strip, proj_buf, &shadow_rgba, &strip_tag);
                strip_rem -= 1;
                if (strip_rem != 0U &&
                    (u32)((pkt_cursor - base_ptr) + ((u32)strip->vert_count * 0x30U)) < GFX_SHADOW_SPR_PACK_LIMIT) {
                    continue;
                }
                GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)(pkt_cursor - base_ptr) >> 4);
                display_context_state = (display_context_state == 0);
                base_ptr = spr_dma_buffers[display_context_state];
                pkt_cursor = base_ptr;
            }
        }
    }
}

void gfx_draw_offscreen_planar_shadow(ModelInstance *model) {
    GfxShadowRgbaQuad fill_rgba = gfx_shadow_fill_rgba;
    GfxSprGifTag strip_tag;
    sceVu0FMATRIX part_view_mat;
    s32 part_idx;

    DrawEnv_PutOffscreen();
    ModelXform_BuildPlanarMatrix(model);
    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelXform_BuildPartMatrix(model, &model->part_nodes[part_idx], model->part_nodes[part_idx].mat);
    }

    sceVu0CopyMatrix(model->part_nodes[1].mat, identity_matrix);
    if ((model->render_flags & 1U) != 0U) {
        for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
            core_propagate_part_matrix(&model->part_nodes[part_idx]);
        }
    }

    strip_tag.word0 = 0U;
    strip_tag.word1 = 0x20024000U;
    strip_tag.word2 = 0x41U;
    strip_tag.word3 = 0U;

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        u16 def_idx;
        ModelPartDef *part_def;
        GfxSprProjVertex *proj_buf;
        GfxSprStripHeader *strip;
        u16 strip_rem;
        u8 *base_ptr;
        u8 *pkt_cursor;
        s32 large_mesh;

        if (model->part_nodes[part_idx].hidden != 0U) {
            continue;
        }
        if ((model->render_flags & 1U) != 0U) {
            ModelAnimEntry *entries = model->anim->tracks[model->anim->active_slot];

            def_idx = entries[part_idx].part_index;
            if (def_idx == 0xFFFFU) {
                continue;
            }
        } else {
            def_idx = (u16)part_idx;
        }

        part_def = &model->part_defs[def_idx];
        Matrix_Multiply(part_view_mat, model->view_mat, model->part_nodes[part_idx].mat);
        Vu0_LoadMatrix(part_view_mat);

        large_mesh = ((s32)part_def->vert_count >= GFX_SHADOW_LARGE_MESH_VERTS);
        proj_buf = large_mesh ? model_proj_vert_buf : GFX_OFFSCREEN_SPR_PROJ_VERTS;
        gfx_w29_h_project_vertices((sceVu0FVECTOR *)proj_buf, (sceVu0FVECTOR *)part_def->verts,
                                   (s32)part_def->vert_count);

        strip = (GfxSprStripHeader *)part_def->strips;
        strip_rem = part_def->strip_count;
        base_ptr = spr_dma_buffers[display_context_state];
        pkt_cursor = base_ptr;
        if (large_mesh) {
            while (strip_rem != 0U) {
                gfx_emit_offscreen_strip(&pkt_cursor, &strip, proj_buf, &fill_rgba, &strip_tag);
                GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)(pkt_cursor - base_ptr) >> 4);
                display_context_state = (display_context_state == 0);
                base_ptr = spr_dma_buffers[display_context_state];
                pkt_cursor = base_ptr;
                strip_rem -= 1;
            }
        } else {
            while (strip_rem != 0U) {
                gfx_emit_offscreen_strip(&pkt_cursor, &strip, proj_buf, &fill_rgba, &strip_tag);
                strip_rem -= 1;
                if (strip_rem != 0U &&
                    (u32)((pkt_cursor - base_ptr) + ((u32)strip->vert_count << 5)) < GFX_OFFSCREEN_SPR_PACK_LIMIT) {
                    continue;
                }
                GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)(pkt_cursor - base_ptr) >> 4);
                display_context_state = (display_context_state == 0);
                base_ptr = spr_dma_buffers[display_context_state];
                pkt_cursor = base_ptr;
            }
        }
    }

    sceGsSyncPath(0, 0);
    DrawEnv_PutScreen();
}

void DrawEnv_PutOffscreen(void) {
    GsDrawPacket packet;

    core_gs_vram_copy_reverse(0x3780, 2, 0, 0, 0, 0x40, 0x40, 0x3840, 2, 0, 0, 0);
    core_gs_vram_copy_reverse(0x3780, 2, 0, 0, 0, 0x40, 0x40, 0x3840, 2, 0, 0x40, 0);
    core_gs_vram_copy_reverse(0x3780, 2, 0, 0, 0, 0x40, 0x40, 0x3840, 2, 0, 0, 0x40);
    core_gs_vram_copy_reverse(0x3780, 2, 0, 0, 0, 0x40, 0x40, 0x3840, 2, 0, 0x40, 0x40);

    packet.tag[0] = 0x8008;
    packet.tag[1] = 0x10000000;
    packet.tag[2] = 0xE;
    packet.tag[3] = 0;
    sceGsSetDefDrawEnv(&packet.env, 0xA, 0x100, 0x80, 0, 0);
    packet.env.scissor = GFX_OFFSCREEN_SCISSOR_REG;
    packet.env.frame = GFX_OFFSCREEN_FRAME_REG;
    FlushCache(0);
    sceGsPutDrawEnv(&packet);
}

void gfx_bind_omd_part_matrices(ModelInstance *model) {
    s32 part_count = (s32)model->part_count;
    u8 *packet_base = model->omd_packet_end - ((s32)model->mesh_count * 0x60 + 0x10);
    s32 animated = (model->render_flags & 1U) != 0U;
    ModelAnimEntry *entries;
    s32 i;

    if (part_count == 0) {
        return;
    }

    entries = animated ? model->anim->tracks[model->anim->active_slot] : NULL;
    for (i = 0; i < part_count; i++) {
        u16 slot_idx = animated ? entries[i].part_index : (u16)i;
        ModelPartNode *part_node;
        void **slot_ptr;

        if (animated && slot_idx == 0xFFFFU) {
            continue;
        }
        part_node = &model->part_nodes[i];
        slot_ptr = (void **)(packet_base + model->omd_slots[slot_idx].offset);
        *slot_ptr = (part_node->hidden != 0U) ? (void *)&gfx_zero_matrix : (void *)part_node;
    }
}
