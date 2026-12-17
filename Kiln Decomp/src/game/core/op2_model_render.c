/* OP2 seam-stitched model projection, lighting, and scratchpad GIF DMA strip submission. */
#include "common.h"
#include "core/op2_model_render.h"
#include "eeregs.h"
#include "gfx/gs.h"
#include "gfx/model_matrix.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <stdint.h>

static s32 op2_clamp_and_cull_vertex(Op2RenderProjVertex *proj, u32 z_max) {
    if (proj->screen_z > z_max ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        proj->clip_flags |= OP2_RENDER_CLIP_FLAG;
        return 1;
    }

    if ((s32)proj->clip_flags < 0) {
        proj->clip_flags = 0U;
    } else if ((s32)proj->clip_flags >= OP2_RENDER_FOG_CLAMP_THRESHOLD) {
        proj->clip_flags = OP2_RENDER_FOG_MAX;
    }

    if ((u32)(proj->screen_x - OP2_RENDER_SCREEN_X_MIN) >= OP2_RENDER_SCREEN_X_SPAN ||
        proj->screen_y < OP2_RENDER_SCREEN_Y_MIN ||
        proj->screen_y > OP2_RENDER_SCREEN_Y_MAX) {
        return 1;
    }

    return 0;
}

static s32 op2_project_part_vertices(ModelInstance *model, ModelPartNode *part_node, ModelPartDef *part_def,
                                     Op2RenderSeamRemap *seam_remap, Op2RenderProjVertex *proj_base, u32 part_z_max) {
    sceVu0FMATRIX mvp_mat;
    u8 *vert_src = (u8 *)part_def->verts;
    Op2RenderProjVertex *proj_dst = proj_base;
    s32 shared_verts = (s32)seam_remap->shared_vert_count;
    s32 rem_part_verts = (s32)part_def->vert_count - shared_verts;
    s32 culled_count = 0;
    s32 triplet_count;
    s32 rem_count;
    s32 i;

    if (shared_verts != 0) {
        Matrix_Multiply(mvp_mat, world_view_matrix, model->part_nodes[seam_remap->parent_part_idx].mat);
        Vu0_LoadMatrix(mvp_mat);
        for (i = 0; i < shared_verts; i++) {
            Vu0_ProjectToScreenFog(proj_dst, vert_src);
            culled_count += op2_clamp_and_cull_vertex(proj_dst, 0xFFFFFFU);
            proj_dst += 1;
            vert_src += 0x10;
        }
    }

    Matrix_Multiply(mvp_mat, world_view_matrix, part_node->mat);
    Vu0_LoadMatrix(mvp_mat);

    for (triplet_count = rem_part_verts / 3; triplet_count > 0; triplet_count--) {
        Vu0_ProjectToScreenFog3(proj_dst, proj_dst + 1, proj_dst + 2, vert_src, vert_src + 0x10, vert_src + 0x20);
        culled_count += op2_clamp_and_cull_vertex(&proj_dst[0], part_z_max);
        culled_count += op2_clamp_and_cull_vertex(&proj_dst[1], part_z_max);
        culled_count += op2_clamp_and_cull_vertex(&proj_dst[2], part_z_max);
        proj_dst += 3;
        vert_src += 0x30;
    }

    for (rem_count = rem_part_verts % 3; rem_count > 0; rem_count--) {
        Vu0_ProjectToScreenFog(proj_dst, vert_src);
        culled_count += op2_clamp_and_cull_vertex(proj_dst, part_z_max);
        proj_dst += 1;
        vert_src += 0x10;
    }

    return culled_count;
}

static void op2_light_part_normals(ModelInstance *model, ModelPartNode *part_node, ModelPartDef *part_def,
                                   Op2RenderSeamRemap *seam_remap, sceVu0FMATRIX base_light_dir_mat,
                                   sceVu0FMATRIX light_color_mat, Op2RenderLitColor *lit_base, f32 *base_color) {
    sceVu0FMATRIX local_light_dir_mat;
    u8 *norm_src = (u8 *)part_def->norms;
    Op2RenderLitColor *lit_dst = lit_base;
    s32 shared_norms = (s32)seam_remap->shared_norm_count;
    s32 rem_part_norms = (s32)part_def->norm_count - shared_norms;
    s32 triplet_count;
    s32 rem_count;
    s32 i;

    Vu0_LoadLightColors(light_color_mat);
    if (shared_norms != 0) {
        Matrix_Multiply3x3(local_light_dir_mat, base_light_dir_mat,
                           model->part_nodes[seam_remap->parent_part_idx].mat);
        Vu0_LoadLightDirections(local_light_dir_mat);
        for (i = 0; i < shared_norms; i++) {
            Vu0_LightColor(lit_dst, norm_src, base_color);
            lit_dst += 1;
            norm_src += 0x10;
        }
    }

    Matrix_Multiply3x3(local_light_dir_mat, base_light_dir_mat, part_node->mat);
    Vu0_LoadLightDirections(local_light_dir_mat);

    for (triplet_count = rem_part_norms / 3; triplet_count > 0; triplet_count--) {
        Vu0_LightColor3(lit_dst, lit_dst + 1, lit_dst + 2, norm_src, norm_src + 0x10, norm_src + 0x20, base_color,
                        base_color, base_color);
        lit_dst += 3;
        norm_src += 0x30;
    }

    for (rem_count = rem_part_norms % 3; rem_count > 0; rem_count--) {
        Vu0_LightColor(lit_dst, norm_src, base_color);
        lit_dst += 1;
        norm_src += 0x10;
    }
}

static void op2_submit_part_strips(ModelPartDef *part_def, Op2RenderProjVertex *proj_base,
                                   Op2RenderLitColor *lit_base, u32 context_mask, s32 use_spr_buffers,
                                   s32 *need_gs_sync, Op2RenderGifTag tex_setup_tag, Op2RenderGifTag strip_tag) {
    Op2RenderStripHeader *strip = (Op2RenderStripHeader *)part_def->strips;
    u16 strip_rem = part_def->strip_count;
    u8 *pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
    u8 *pkt_cursor = pkt_base;

    if (strip_rem == 0U) {
        return;
    }

    do {
        u16 tri_vert_count = strip->vert_count;
        Op2RenderStripVertex *strip_vert = (Op2RenderStripVertex *)(strip + 1);
        GsAdPair *ad_pairs;
        s32 clip_shift = 0;

        *(Op2RenderGifTag *)pkt_cursor = tex_setup_tag;
        pkt_cursor += sizeof(Op2RenderGifTag);

        ad_pairs = (GsAdPair *)pkt_cursor;
        ad_pairs[0].data = strip->tex1;
        ad_pairs[0].reg = GS_REG_TEX1_1;
        ad_pairs[1].data = strip->tex0;
        ad_pairs[1].reg = GS_REG_TEX0_1;
        ad_pairs[2].data = 0;
        ad_pairs[2].reg = GS_REG_CLAMP_1;
        pkt_cursor += 3 * sizeof(GsAdPair);

        strip_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
        strip_tag.word1 = (((u32)(strip->prim_flags & 0x7FFU) << 15) | context_mask | OP2_RENDER_STRIP_PRIM_BASE);
        *(Op2RenderGifTag *)pkt_cursor = strip_tag;
        pkt_cursor += sizeof(Op2RenderGifTag);

        while (tri_vert_count != 0U) {
            Op2RenderProjVertex *proj = &proj_base[strip_vert->vert_index];
            Op2RenderLitColor *lit = &lit_base[strip_vert->norm_index];
            Op2RenderGifVertex *out_vert = (Op2RenderGifVertex *)pkt_cursor;

            out_vert->st_s = strip_vert->tex_u;
            out_vert->st_t = strip_vert->tex_v;
            out_vert->st_q = 1.0f;
            out_vert->rgba_r = lit->rgba[0];
            out_vert->rgba_g = lit->rgba[1];
            out_vert->rgba_b = lit->rgba[2];
            out_vert->rgba_a = lit->rgba[3];
            out_vert->xyz_x = proj->screen_x;
            out_vert->xyz_y = proj->screen_y;
            out_vert->xyz_z = (s32)proj->screen_z;
            out_vert->xyz_f = (s32)proj->clip_flags;

            clip_shift = ((clip_shift << 1) & 7) | (s32)((proj->clip_flags & OP2_RENDER_CLIP_FLAG) >> 15);
            if (clip_shift != 0) {
                out_vert->xyz_f |= (s32)OP2_RENDER_CLIP_FLAG;
            }

            tri_vert_count -= 1;
            strip_vert += 1;
            pkt_cursor += sizeof(Op2RenderGifVertex);
        }

        strip = (Op2RenderStripHeader *)strip_vert;
        if (!use_spr_buffers || strip_rem == 1U ||
            (u32)(pkt_cursor - pkt_base) + (u32)strip->vert_count * sizeof(Op2RenderGifVertex) >=
                OP2_RENDER_SPR_FLUSH_LIMIT) {
            if (*need_gs_sync != 0) {
                *need_gs_sync = 0;
                sceGsSyncPath(0, 0);
            }
            GifDma_SendSprChain((u32)(uintptr_t)pkt_base, (u32)(pkt_cursor - pkt_base) >> 4);
            display_context_state = (display_context_state == 0);
            pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
            pkt_cursor = pkt_base;
        }

        strip_rem -= 1;
    } while (strip_rem != 0U);
}

void core_render_op2_model(ModelInstance *model) {
    f32 base_color[4] = { 128.0f, 128.0f, 128.0f, 128.0f };
    f32 fog_first[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 fog_second[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    sceVu0FMATRIX base_light_dir_mat;
    sceVu0FMATRIX light_color_mat;
    Op2RenderGifTag tex_setup_tag;
    Op2RenderGifTag strip_tag;
    u32 context_mask;
    s32 need_gs_sync = 1;
    s32 part_idx;

    context_mask = (stage_control->sky_fog_enable != 0U) ? OP2_RENDER_PRIM_CONTEXT_FOG_ON
                                                         : OP2_RENDER_PRIM_CONTEXT_FOG_OFF;

    tex_setup_tag.word0 = OP2_RENDER_TEX_SETUP_NLOOP;
    tex_setup_tag.word1 = OP2_RENDER_TEX_SETUP_PRIM_REGS;
    tex_setup_tag.word2 = OP2_RENDER_TEX_SETUP_REG_AD;
    tex_setup_tag.word3 = 0U;

    strip_tag.word2 = OP2_RENDER_STRIP_REGS;
    strip_tag.word3 = 0U;

    fog_first[3] = stage_default_fog_terms[2];
    fog_second[3] = stage_default_fog_terms[3];
    Vu0_LoadFogTerms(fog_first, fog_second);
    gfx_build_model_light_matrices(model, base_light_dir_mat, light_color_mat);

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelPartNode *part_node = &model->part_nodes[part_idx];
        ModelAnimState *anim;
        u16 part_def_idx;
        ModelPartDef *part_def;
        Op2RenderSeamRemap *seam_remap;
        Op2RenderProjVertex *proj_base;
        Op2RenderLitColor *lit_base;
        s32 vert_count;
        s32 norm_count;
        s32 use_spr_buffers;
        u32 part_z_max;
        s32 culled_count;

        if (part_node->hidden != 0U) {
            continue;
        }

        anim = model->anim;
        part_def_idx = anim->tracks[anim->active_slot][part_idx].part_index;
        if (part_def_idx == 0xFFFFU) {
            continue;
        }

        part_def = &model->part_defs[part_def_idx];
        seam_remap = &((Op2RenderSeamRemap *)model->op2_extra)[part_def_idx];
        vert_count = (s32)part_def->vert_count;
        norm_count = (s32)part_def->norm_count;
        use_spr_buffers = ((vert_count + norm_count) < OP2_RENDER_SPR_VERT_NORM_LIMIT);

        if (use_spr_buffers) {
            proj_base = OP2_RENDER_SPR_PROJ_VERTS;
            lit_base = (Op2RenderLitColor *)(proj_base + vert_count);
            part_z_max = 0xFFFFF0U;
        } else {
            proj_base = model_proj_vert_buf;
            lit_base = model_lit_color_buf;
            part_z_max = 0xFFFFFFU;
        }

        culled_count = op2_project_part_vertices(model, part_node, part_def, seam_remap, proj_base, part_z_max);
        if (culled_count >= vert_count) {
            continue;
        }

        op2_light_part_normals(model, part_node, part_def, seam_remap, base_light_dir_mat, light_color_mat, lit_base,
                               base_color);
        op2_submit_part_strips(part_def, proj_base, lit_base, context_mask, use_spr_buffers, &need_gs_sync,
                               tex_setup_tag, strip_tag);
    }
}
