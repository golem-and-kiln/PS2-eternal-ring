/* VU0 scratchpad projection, lighting, and sphere environment-map model renderers. */
#include "common.h"
#include "core/vu0_model_render.h"
#include "eeregs.h"
#include "gfx/gs.h"
#include "gfx/model_matrix.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <libvu0.h>
#include <math.h>
#include <stdint.h>

static void vu0_model_clamp_fog_and_clip(Vu0ModelProjVertex *proj) {
    s32 fog_fixed = (s32)proj->clip_flags;

    if (fog_fixed < 0) {
        proj->clip_flags = 0U;
    } else if (fog_fixed >= VU0_MODEL_FOG_CLAMP_THRESHOLD) {
        proj->clip_flags = VU0_MODEL_FOG_MAX;
    }

    if (proj->screen_z > 0xFFFFFFU ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        proj->clip_flags |= VU0_MODEL_CLIP_FLAG;
    }
}

static s32 vu0_model_clamp_and_cull_vertex(Vu0ModelProjVertex *proj) {
    if (proj->screen_z > 0xFFFFFFU ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        proj->clip_flags |= VU0_MODEL_CLIP_FLAG;
        return 1;
    }

    if ((s32)proj->clip_flags < 0) {
        proj->clip_flags = 0U;
    } else if ((s32)proj->clip_flags >= VU0_MODEL_FOG_CLAMP_THRESHOLD) {
        proj->clip_flags = VU0_MODEL_FOG_MAX;
    }

    if ((u32)(proj->screen_x - VU0_MODEL_SCREEN_X_MIN) >= VU0_MODEL_SCREEN_X_SPAN ||
        proj->screen_y < VU0_MODEL_SCREEN_Y_MIN ||
        proj->screen_y > VU0_MODEL_SCREEN_Y_MAX) {
        return 1;
    }

    return 0;
}

static void vu0_model_compute_env_uv(const f32 *eye_dir, const f32 *normal, Vu0ModelEnvUv *out_uv) {
    f32 dot2 = 2.0f * (eye_dir[0] * normal[0] + eye_dir[1] * normal[1] + eye_dir[2] * normal[2]);
    f32 refl_x = normal[0] * dot2 - eye_dir[0];
    f32 refl_y = normal[1] * dot2 - eye_dir[1];
    f32 refl_z = (normal[2] * dot2 - eye_dir[2]) + 1.0f;
    f32 denom = sqrtf(refl_x * refl_x + refl_y * refl_y + refl_z * refl_z);
    f32 inv_2len = 0.5f / denom;

    out_uv->tex_s = refl_x * inv_2len + 0.5f;
    out_uv->tex_t = refl_y * inv_2len + 0.5f;
    out_uv->tex_q = 1.0f;
}

static u8 *vu0_model_write_strip_setup(u8 *pkt_cursor, Vu0ModelGifTag tex_setup_tag, Vu0ModelGifTag strip_tag,
                                       u64 tex1_val, u64 tex1_reg, u64 tex0_val, u64 tex0_reg, u64 clamp_reg) {
    GsAdPair *ad_pairs;

    *(Vu0ModelGifTag *)pkt_cursor = tex_setup_tag;
    pkt_cursor += sizeof(Vu0ModelGifTag);

    ad_pairs = (GsAdPair *)pkt_cursor;
    ad_pairs[0].data = tex1_val;
    ad_pairs[0].reg = tex1_reg;
    ad_pairs[1].data = tex0_val;
    ad_pairs[1].reg = tex0_reg;
    ad_pairs[2].data = 0ULL;
    ad_pairs[2].reg = clamp_reg;
    pkt_cursor += 3 * sizeof(GsAdPair);

    *(Vu0ModelGifTag *)pkt_cursor = strip_tag;
    return pkt_cursor + sizeof(Vu0ModelGifTag);
}

void core_render_vu0_model_ctx2(Vu0ModelInstance *model) {
    Vu0ModelVec4f base_color_f = gfx_sky_default_color_f;
    Vu0ModelVec4i base_color_i = gfx_sky_default_color_i;
    f32 fog_first[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 fog_second[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vu0ModelGifTag tex_setup_tag;
    Vu0ModelGifTag strip_tag;
    u32 context_mask;
    s32 need_gs_sync = 1;
    s32 part_idx;

    context_mask = (stage_control->sky_fog_enable != 0U)
                       ? (VU0_MODEL_PRIM_CTXT2_BIT | VU0_MODEL_PRIM_FGE_BIT)
                       : VU0_MODEL_PRIM_CTXT2_BIT;
    Vector_ToInt(base_color_i.vec, base_color_f.vec);

    tex_setup_tag.word0 = VU0_MODEL_TEX_SETUP_NLOOP;
    tex_setup_tag.word1 = VU0_MODEL_TEX_SETUP_PRIM_REGS;
    tex_setup_tag.word2 = VU0_MODEL_TEX_SETUP_REG_AD;
    tex_setup_tag.word3 = 0U;

    strip_tag.word2 = VU0_MODEL_STRIP_REGS;
    strip_tag.word3 = 0U;

    fog_first[3] = stage_default_fog_terms[2];
    fog_second[3] = stage_default_fog_terms[3];
    Vu0_LoadFogTerms(fog_first, fog_second);

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        Vu0ModelPartNode *part_node = &model->part_nodes[part_idx];
        u16 part_def_idx;
        ModelPartDef *part_def;
        Vu0ModelSeamRemap *seam_remap;
        Vu0ModelProjVertex *proj_dst;
        u8 *vert_src;
        sceVu0FMATRIX mvp_mat;
        s32 culled_count = 0;
        s32 shared_verts;
        s32 rem_verts;
        s32 triplet_count;
        s32 rem_count;
        Vu0ModelStripHeader *strip;
        u16 strip_rem;
        u8 *pkt_base;
        u8 *pkt_cursor;
        s32 i;

        if (part_node->hidden != 0U) {
            continue;
        }

        if ((model->render_flags & 1U) != 0U) {
            ModelAnimState *anim = model->anim;
            part_def_idx = anim->tracks[anim->active_slot][part_idx].part_index;
            if (part_def_idx == 0xFFFFU) {
                continue;
            }
        } else {
            part_def_idx = (u16)part_idx;
        }

        seam_remap = &model->op2_extra[part_def_idx];
        part_def = &model->part_defs[part_def_idx];
        proj_dst = VU0_MODEL_SPR_PROJ_VERTS;
        vert_src = (u8 *)part_def->verts;
        shared_verts = (s32)seam_remap->shared_vert_count;

        if (shared_verts != 0) {
            Matrix_Multiply(mvp_mat, world_view_matrix, model->part_nodes[seam_remap->parent_part_idx].mat);
            Vu0_LoadMatrix(mvp_mat);
            for (i = 0; i < shared_verts; i++) {
                Vu0_ProjectToScreenFog(proj_dst, vert_src);
                culled_count += vu0_model_clamp_and_cull_vertex(proj_dst);
                proj_dst += 1;
                vert_src += 0x10;
            }
        }

        Matrix_Multiply(mvp_mat, world_view_matrix, part_node->mat);
        Vu0_LoadMatrix(mvp_mat);

        rem_verts = (s32)part_def->vert_count - shared_verts;
        for (triplet_count = rem_verts / 3; triplet_count > 0; triplet_count--) {
            Vu0_ProjectToScreenFog3(proj_dst, proj_dst + 1, proj_dst + 2, vert_src, vert_src + 0x10, vert_src + 0x20);
            culled_count += vu0_model_clamp_and_cull_vertex(&proj_dst[0]);
            culled_count += vu0_model_clamp_and_cull_vertex(&proj_dst[1]);
            culled_count += vu0_model_clamp_and_cull_vertex(&proj_dst[2]);
            proj_dst += 3;
            vert_src += 0x30;
        }

        for (rem_count = rem_verts % 3; rem_count > 0; rem_count--) {
            Vu0_ProjectToScreenFog(proj_dst, vert_src);
            culled_count += vu0_model_clamp_and_cull_vertex(proj_dst);
            proj_dst += 1;
            vert_src += 0x10;
        }

        if (culled_count >= (s32)part_def->vert_count) {
            continue;
        }

        strip = (Vu0ModelStripHeader *)part_def->strips;
        strip_rem = part_def->strip_count;
        if (strip_rem == 0U) {
            continue;
        }

        pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
        pkt_cursor = pkt_base;

        do {
            u16 tri_vert_count = strip->vert_count;
            Vu0ModelStripVertex *strip_vert = (Vu0ModelStripVertex *)(strip + 1);
            s32 clip_shift = 0;

            strip_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
            strip_tag.word1 =
                ((((u32)(strip->prim_flags & 0x7FFU) << 15) | VU0_MODEL_STRIP_PRIM_BASE) & ~VU0_MODEL_PRIM_ABE_BIT) |
                context_mask;
            pkt_cursor = vu0_model_write_strip_setup(pkt_cursor, tex_setup_tag, strip_tag, strip->tex1,
                                                     VU0_MODEL_GS_REG_TEX1_2, strip->tex0, VU0_MODEL_GS_REG_TEX0_2,
                                                     VU0_MODEL_GS_REG_CLAMP_2);

            while (tri_vert_count != 0U) {
                Vu0ModelProjVertex *proj = &VU0_MODEL_SPR_PROJ_VERTS[strip_vert->vert_index];
                Vu0ModelGifVertex *out_vert = (Vu0ModelGifVertex *)pkt_cursor;

                out_vert->st_s = strip_vert->tex_u;
                out_vert->st_t = strip_vert->tex_v;
                out_vert->st_q = 1.0f;
                out_vert->rgba_r = base_color_i.vec[0];
                out_vert->rgba_g = base_color_i.vec[1];
                out_vert->rgba_b = base_color_i.vec[2];
                out_vert->rgba_a = base_color_i.vec[3];
                out_vert->xyz_x = proj->screen_x;
                out_vert->xyz_y = proj->screen_y;
                out_vert->xyz_z = (s32)proj->screen_z;
                out_vert->xyz_f = (s32)proj->clip_flags;

                clip_shift = ((clip_shift << 1) & 7) | (s32)((proj->clip_flags & VU0_MODEL_CLIP_FLAG) >> 15);
                if (clip_shift != 0) {
                    out_vert->xyz_f |= (s32)VU0_MODEL_CLIP_FLAG;
                }

                tri_vert_count -= 1;
                strip_vert += 1;
                pkt_cursor += sizeof(Vu0ModelGifVertex);
            }

            strip = (Vu0ModelStripHeader *)strip_vert;
            if (strip_rem == 1U ||
                (u32)(pkt_cursor - pkt_base) + (u32)strip->vert_count * sizeof(Vu0ModelGifVertex) >=
                    VU0_MODEL_SPR_FLUSH_LIMIT) {
                if (need_gs_sync != 0) {
                    need_gs_sync = 0;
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
}

void core_render_vu0_model_lit_envmap(Vu0ModelInstance *model) {
    Vu0ModelVec4f base_color_f = gfx_sky_default_color_f;
    f32 fog_first[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 fog_second[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vu0ModelRenderScratchpad *spr = VU0_MODEL_SPR_SCRATCHPAD;
    u32 sky_fog_bit;
    s32 need_gs_sync = 1;
    s32 part_idx;

    sky_fog_bit = (stage_control->sky_fog_enable != 0U) ? VU0_MODEL_PRIM_FGE_BIT : 0U;

    spr->tex_setup_tag.word0 = VU0_MODEL_TEX_SETUP_NLOOP;
    spr->tex_setup_tag.word1 = VU0_MODEL_TEX_SETUP_PRIM_REGS;
    spr->tex_setup_tag.word2 = VU0_MODEL_TEX_SETUP_REG_AD;
    spr->tex_setup_tag.word3 = 0U;

    spr->strip_tag.word2 = VU0_MODEL_STRIP_REGS;
    spr->strip_tag.word3 = 0U;

    fog_first[3] = stage_default_fog_terms[2];
    fog_second[3] = stage_default_fog_terms[3];
    Vu0_LoadFogTerms(fog_first, fog_second);

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        Vu0ModelPartNode *part_node = &model->part_nodes[part_idx];
        u16 part_def_idx;
        ModelPartDef *part_def;
        Vu0ModelSeamRemap *seam_remap;
        Vu0ModelProjVertex *proj_dst;
        Vu0ModelLitColor *lit_dst;
        sceVu0FMATRIX base_light_dir_mat;
        sceVu0FMATRIX light_color_mat;
        u8 *vert_src;
        u8 *norm_src;
        s32 shared_verts;
        s32 triplet_count;
        s32 rem_count;
        Vu0ModelStripHeader *strip;
        u16 strip_rem;
        s32 i;

        if (part_node->hidden != 0U) {
            continue;
        }

        if ((model->render_flags & 1U) != 0U) {
            ModelAnimState *anim = model->anim;
            part_def_idx = anim->tracks[anim->active_slot][part_idx].part_index;
            if (part_def_idx == 0xFFFFU) {
                continue;
            }
        } else {
            part_def_idx = (u16)part_idx;
        }

        seam_remap = &model->op2_extra[part_def_idx];
        part_def = &model->part_defs[part_def_idx];
        spr->vert_count = (s32)part_def->vert_count;
        spr->norm_count = (s32)part_def->norm_count;
        spr->cur_part_def = part_def;

        proj_dst = model_proj_vert_buf;
        vert_src = (u8 *)part_def->verts;
        shared_verts = (s32)seam_remap->shared_vert_count;

        if (shared_verts != 0) {
            Matrix_Multiply(spr->mvp_mat, world_view_matrix, model->part_nodes[seam_remap->parent_part_idx].mat);
            Vu0_LoadMatrix(spr->mvp_mat);
            for (i = 0; i < shared_verts; i++) {
                Vu0_ProjectToScreenFog(proj_dst, vert_src);
                vu0_model_clamp_fog_and_clip(proj_dst);
                proj_dst += 1;
                vert_src += 0x10;
            }
        }

        spr->vert_count -= shared_verts;
        Matrix_Multiply(spr->mvp_mat, world_view_matrix, part_node->mat);
        Vu0_LoadMatrix(spr->mvp_mat);

        for (triplet_count = spr->vert_count / 3; triplet_count > 0; triplet_count--) {
            Vu0_ProjectToScreenFog3(proj_dst, proj_dst + 1, proj_dst + 2, vert_src, vert_src + 0x10, vert_src + 0x20);
            vu0_model_clamp_fog_and_clip(&proj_dst[0]);
            vu0_model_clamp_fog_and_clip(&proj_dst[1]);
            vu0_model_clamp_fog_and_clip(&proj_dst[2]);
            proj_dst += 3;
            vert_src += 0x30;
        }

        for (rem_count = spr->vert_count % 3; rem_count > 0; rem_count--) {
            Vu0_ProjectToScreenFog(proj_dst, vert_src);
            vu0_model_clamp_fog_and_clip(proj_dst);
            proj_dst += 1;
            vert_src += 0x10;
        }

        lit_dst = model_lit_color_buf;
        norm_src = (u8 *)part_def->norms;
        gfx_build_model_light_matrices(model, base_light_dir_mat, light_color_mat);
        Vu0_LoadLightColors(light_color_mat);

        if (shared_verts != 0) {
            s32 shared_norms = (s32)seam_remap->shared_norm_count;

            Matrix_Multiply(spr->light_mat, base_light_dir_mat, model->part_nodes[seam_remap->parent_part_idx].mat);
            Vu0_LoadLightDirections(spr->light_mat);
            for (i = 0; i < shared_norms; i++) {
                Vu0_LightColor(lit_dst, norm_src, base_color_f.vec);
                lit_dst += 1;
                norm_src += 0x10;
            }
        }

        Matrix_Multiply(spr->light_mat, base_light_dir_mat, part_node->mat);
        Vu0_LoadLightDirections(spr->light_mat);
        spr->norm_count -= (s32)seam_remap->shared_norm_count;

        for (triplet_count = spr->norm_count / 3; triplet_count > 0; triplet_count--) {
            Vu0_LightColor3(lit_dst, lit_dst + 1, lit_dst + 2, norm_src, norm_src + 0x10, norm_src + 0x20,
                            base_color_f.vec, base_color_f.vec, base_color_f.vec);
            lit_dst += 3;
            norm_src += 0x30;
        }

        for (rem_count = spr->norm_count % 3; rem_count > 0; rem_count--) {
            Vu0_LightColor(lit_dst, norm_src, base_color_f.vec);
            lit_dst += 1;
            norm_src += 0x10;
        }

        if (part_node->env_map_enabled != 0U) {
            sceVu0FMATRIX inv_part_mat;
            f32 eye_dir[4];
            Vu0ModelEnvUv *uv_dst = ring_pause_menu_buf;
            f32 *env_norm = (f32 *)part_def->norms;

            sceVu0InversMatrix(inv_part_mat, part_node->mat);
            Vector_ApplyMatrix(eye_dir, inv_part_mat, game_camera.pos);
            Vu0_ApplyMatrixNoTranslate(eye_dir, view_proj_matrix_a, eye_dir);
            sceVu0Normalize(eye_dir, eye_dir);

            spr->norm_count = (s32)part_def->norm_count;
            for (i = 0; i < spr->norm_count; i++) {
                vu0_model_compute_env_uv(eye_dir, env_norm, uv_dst);
                uv_dst += 1;
                env_norm += 4;
            }
        }

        if (need_gs_sync != 0) {
            need_gs_sync = 0;
            sceGsSyncPath(0, 0);
        }

        part_def = spr->cur_part_def;
        strip = (Vu0ModelStripHeader *)part_def->strips;
        for (strip_rem = part_def->strip_count; strip_rem != 0U; strip_rem--) {
            u16 tri_vert_count = strip->vert_count;
            Vu0ModelStripVertex *strip_vert = (Vu0ModelStripVertex *)(strip + 1);
            u8 *pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
            u8 *pkt_cursor = pkt_base;
            s32 clip_shift = 0;

            spr->strip_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
            spr->strip_tag.word1 = ((u32)(strip->prim_flags & 0x7FFU) << 15) | sky_fog_bit | VU0_MODEL_STRIP_PRIM_BASE;
            pkt_cursor = vu0_model_write_strip_setup(pkt_cursor, spr->tex_setup_tag, spr->strip_tag, strip->tex1,
                                                     GS_REG_TEX1_1, strip->tex0, GS_REG_TEX0_1, GS_REG_CLAMP_1);

            while (tri_vert_count != 0U) {
                Vu0ModelProjVertex *proj = &model_proj_vert_buf[strip_vert->vert_index];
                Vu0ModelLitColor *lit = &model_lit_color_buf[strip_vert->norm_index];
                Vu0ModelGifVertex *out_vert = (Vu0ModelGifVertex *)pkt_cursor;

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

                clip_shift = ((clip_shift << 1) & 7) | (s32)((proj->clip_flags & VU0_MODEL_CLIP_FLAG) >> 15);
                if (clip_shift != 0) {
                    out_vert->xyz_f |= (s32)VU0_MODEL_CLIP_FLAG;
                }

                tri_vert_count -= 1;
                strip_vert += 1;
                pkt_cursor += sizeof(Vu0ModelGifVertex);
            }

            strip = (Vu0ModelStripHeader *)strip_vert;
            GifDma_SendSprChain((u32)(uintptr_t)pkt_base, (u32)(pkt_cursor - pkt_base) >> 4);
            display_context_state = (display_context_state == 0);
        }

        if (part_node->env_map_enabled != 0U) {
            part_def = spr->cur_part_def;
            strip = (Vu0ModelStripHeader *)part_def->strips;
            for (strip_rem = part_def->strip_count; strip_rem != 0U; strip_rem--) {
                u16 tri_vert_count = strip->vert_count;
                Vu0ModelStripVertex *strip_vert = (Vu0ModelStripVertex *)(strip + 1);
                u8 *pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
                u8 *pkt_cursor = pkt_base;
                s32 clip_shift = 0;

                spr->strip_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
                spr->strip_tag.word1 = ((u32)(strip->prim_flags & 0x7FFU) << 15) | VU0_MODEL_ENV_PRIM_BASE;
                pkt_cursor = vu0_model_write_strip_setup(pkt_cursor, spr->tex_setup_tag, spr->strip_tag,
                                                         VU0_MODEL_ENV_TEX1, VU0_MODEL_GS_REG_TEX1_2,
                                                         VU0_MODEL_ENV_TEX0, VU0_MODEL_GS_REG_TEX0_2,
                                                         VU0_MODEL_GS_REG_CLAMP_2);

                while (tri_vert_count != 0U) {
                    Vu0ModelProjVertex *proj = &model_proj_vert_buf[strip_vert->vert_index];
                    Vu0ModelLitColor *lit = &model_lit_color_buf[strip_vert->norm_index];
                    Vu0ModelEnvUv *env_uv = &ring_pause_menu_buf[strip_vert->norm_index];
                    Vu0ModelGifVertex *out_vert = (Vu0ModelGifVertex *)pkt_cursor;

                    out_vert->st_s = env_uv->tex_s;
                    out_vert->st_t = env_uv->tex_t;
                    out_vert->st_q = env_uv->tex_q;
                    out_vert->rgba_r = lit->rgba[0];
                    out_vert->rgba_g = lit->rgba[1];
                    out_vert->rgba_b = lit->rgba[2];
                    out_vert->rgba_a = (s32)proj->clip_flags >> 5;
                    out_vert->xyz_x = proj->screen_x;
                    out_vert->xyz_y = proj->screen_y;
                    out_vert->xyz_z = (s32)proj->screen_z + VU0_MODEL_ENV_Z_BIAS;
                    out_vert->xyz_f = (s32)proj->clip_flags;

                    clip_shift = ((clip_shift << 1) & 7) | (s32)((proj->clip_flags & VU0_MODEL_CLIP_FLAG) >> 15);
                    if (clip_shift != 0) {
                        out_vert->xyz_f |= (s32)VU0_MODEL_CLIP_FLAG;
                    }

                    tri_vert_count -= 1;
                    strip_vert += 1;
                    pkt_cursor += sizeof(Vu0ModelGifVertex);
                }

                strip = (Vu0ModelStripHeader *)strip_vert;
                GifDma_SendSprChain((u32)(uintptr_t)pkt_base, (u32)(pkt_cursor - pkt_base) >> 4);
                display_context_state = (display_context_state == 0);
            }
        }
    }
}
