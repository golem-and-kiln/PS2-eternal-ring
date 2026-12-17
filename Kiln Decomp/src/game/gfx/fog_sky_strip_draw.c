/* Scratchpad fogged model strip and sky dome mesh renderers using VU0 screen projection. */
#include "common.h"
#include "eeregs.h"
#include "gfx/fog_sky_strip_draw.h"
#include "gfx/gs.h"
#include "gfx/model_matrix.h"
#include "gfx/model_mesh_bind.h"
#include "gfx/spr_prim_draw.h"
#include "gfx/texture.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <stdint.h>

static void gfx_clamp_fog_proj_vertex(GfxSprProjVertex *proj, s32 *neg_fog_count, s32 *out_bounds_count) {
    if (proj->screen_z > 0xFFFFFFU ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        if (out_bounds_count != NULL) {
            *out_bounds_count += 1;
        }
        proj->clip_flags |= 0x8000U;
    } else {
        s32 fog_fixed = (s32)proj->clip_flags;

        if (fog_fixed < 0) {
            proj->clip_flags = 0U;
            if (neg_fog_count != NULL) {
                *neg_fog_count += 1;
            }
        } else if (fog_fixed >= GFX_FOG_CLAMP_THRESHOLD) {
            proj->clip_flags = GFX_FOG_MAX_VAL;
        }
    }
}

static void gfx_clamp_sky_radial_fog_vertex(GfxSprProjVertex *proj, s32 radial_fog) {
    if (radial_fog < 0) {
        proj->clip_flags = 0U;
    } else if (radial_fog >= GFX_FOG_CLAMP_THRESHOLD) {
        proj->clip_flags = GFX_FOG_MAX_VAL;
    } else {
        proj->clip_flags = (u32)radial_fog;
    }

    if (proj->screen_z > 0xFFFFFFU ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        proj->clip_flags |= 0x8000U;
    }
}

static void gfx_draw_fogged_model_strips_with_mask(ModelInstance *model, void *color, u32 prim_mask) {
    s32 color_int[4];
    f32 fog_first[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 fog_second[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    GfxSprGifTag tex_setup_tag;
    GfxSprGifTag strip_tag;
    s32 part_idx;

    Vector_ToInt(color_int, color);
    tex_setup_tag.word0 = 0x8003U;
    tex_setup_tag.word1 = 0x10004000U;
    tex_setup_tag.word2 = 0xEU;
    tex_setup_tag.word3 = 0U;

    strip_tag.word2 = 0x412U;
    strip_tag.word3 = 0U;

    fog_first[3] = stage_default_fog_terms[2];
    fog_second[3] = stage_default_fog_terms[3];
    Vu0_LoadFogTerms(fog_first, fog_second);

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelPartNode *part_node = &model->part_nodes[part_idx];
        ModelPartDef *part_def;
        sceVu0FMATRIX vu0_mat;
        u8 *vert_src;
        GfxSprProjVertex *proj_dst;
        GfxSprStripHeader *strip;
        s32 vert_count;
        s32 neg_fog_count;
        s32 out_bounds_count;
        s32 triplet_count;
        s32 rem_verts;
        u16 strip_rem;

        if (part_node->hidden != 0) {
            continue;
        }

        part_def = &model->part_defs[part_idx];
        Matrix_Multiply(vu0_mat, model->view_mat, part_node->mat);
        Vu0_LoadMatrix(vu0_mat);

        vert_count = (s32)part_def->vert_count;
        vert_src = (u8 *)part_def->verts;
        proj_dst = GFX_FOG_SKY_SPR_PROJ_VERTS;
        neg_fog_count = 0;
        out_bounds_count = 2;

        for (triplet_count = vert_count / 3; triplet_count > 0; triplet_count--) {
            Vu0_ProjectToScreenFog3(proj_dst, proj_dst + 1, proj_dst + 2,
                                    vert_src, vert_src + 0x10, vert_src + 0x20);
            gfx_clamp_fog_proj_vertex(&proj_dst[0], &neg_fog_count, &out_bounds_count);
            gfx_clamp_fog_proj_vertex(&proj_dst[1], &neg_fog_count, &out_bounds_count);
            gfx_clamp_fog_proj_vertex(&proj_dst[2], &neg_fog_count, &out_bounds_count);
            proj_dst += 3;
            vert_src += 0x30;
        }

        for (rem_verts = vert_count % 3; rem_verts > 0; rem_verts--) {
            Vu0_ProjectToScreenFog(proj_dst, vert_src);
            gfx_clamp_fog_proj_vertex(proj_dst, &neg_fog_count, &out_bounds_count);
            proj_dst += 1;
            vert_src += 0x10;
        }

        if (neg_fog_count >= vert_count || out_bounds_count >= vert_count) {
            continue;
        }

        strip = (GfxSprStripHeader *)part_def->strips;
        strip_rem = part_def->strip_count;
        while (strip_rem != 0) {
            u16 tri_vert_count = strip->vert_count;
            s32 clip_shift = 0;
            u8 *pkt_base = spr_dma_buffers[display_context_state];
            u8 *pkt_cursor = pkt_base;
            GfxSprStripVertex *strip_vert = (GfxSprStripVertex *)(strip + 1);
            s32 qwc;

            if (gfx_spr_cached_tex0 != strip->tex0) {
                GsAdPair *ad_pairs;

                *(GfxSprGifTag *)pkt_cursor = tex_setup_tag;
                pkt_cursor += sizeof(GfxSprGifTag);
                ad_pairs = (GsAdPair *)pkt_cursor;
                ad_pairs[0].data = strip->tex1;
                ad_pairs[0].reg = GS_REG_TEX1_2;
                ad_pairs[1].data = strip->tex0;
                ad_pairs[1].reg = GFX_GS_REG_TEX0_2;
                ad_pairs[2].data = 0;
                ad_pairs[2].reg = GFX_GS_REG_CLAMP_2;
                pkt_cursor += 3 * sizeof(GsAdPair);
                gfx_spr_cached_tex0 = strip->tex0;
            }

            strip_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
            strip_tag.word1 = ((((u32)(strip->prim_flags & 0x7FFU) << 15) | 0x30004000U) & prim_mask) | 0x01100000U;
            *(GfxSprGifTag *)pkt_cursor = strip_tag;
            pkt_cursor += sizeof(GfxSprGifTag);

            while (tri_vert_count != 0) {
                GfxSprProjVertex *proj = &GFX_FOG_SKY_SPR_PROJ_VERTS[strip_vert->vert_index];
                GfxSprTriVertex *out_vert = (GfxSprTriVertex *)pkt_cursor;

                out_vert->st_s = strip_vert->tex_u;
                out_vert->st_t = strip_vert->tex_v;
                out_vert->st_q = 1.0f;
                out_vert->rgba_r = color_int[0];
                out_vert->rgba_g = color_int[1];
                out_vert->rgba_b = color_int[2];
                out_vert->rgba_a = color_int[3];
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
                pkt_cursor += sizeof(GfxSprTriVertex);
            }

            strip = (GfxSprStripHeader *)strip_vert;
            qwc = (s32)(pkt_cursor - pkt_base) >> 4;
            GifDma_SendSprChain((u32)(uintptr_t)pkt_base, (u32)qwc);
            display_context_state = (display_context_state == 0);
            strip_rem -= 1;
        }
    }
}

void gfx_draw_fogged_model_strips(ModelInstance *model, void *color) {
    gfx_draw_fogged_model_strips_with_mask(model, color, 0xFFFFFFFFU);
}

void gfx_draw_fogged_model_strips_opaque(ModelInstance *model, void *color) {
    gfx_draw_fogged_model_strips_with_mask(model, color, 0xFFDFFFFFU);
}

void gfx_draw_sky_dome_model(ModelInstance *model, s32 build_sky_billboard) {
    GfxFogSkyVec4f sky_color_f = gfx_sky_default_color_f;
    GfxFogSkyVec4i sky_color_i = gfx_sky_default_color_i;
    f32 fog_first[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 fog_second[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    GfxSprGifTag tex_setup_tag;
    GfxSprGifTag strip_tag;
    s32 sync_pending = 1;
    u32 fog_enable_bit = 0x00100000U;
    s32 sky_y_shift;
    s32 part_idx;
    u32 prim_base;

    Texture_SendTexFlush();
    Vector_Scale(sky_color_f.vec, gfx_sky_base_color_vec, 255.0f);
    Vector_ToInt(sky_color_i.vec, sky_color_f.vec);

    if (stage_control->sky_fog_enable == 0) {
        fog_enable_bit = 0U;
    }
    sky_y_shift = -(stage_meta_table[current_stage_id].sky_y_offset << 4);

    if (build_sky_billboard != 0) {
        ModelXform_BuildSkyBillboardMatrix(model, model->rot, model->scale);
    }

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelPartNode *part_node = &model->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(model, part_node, part_node->mat);
    }

    tex_setup_tag.word0 = 0x8005U;
    tex_setup_tag.word1 = 0x10004000U;
    tex_setup_tag.word2 = 0xEU;
    tex_setup_tag.word3 = 0U;

    strip_tag.word2 = 0x412U;
    strip_tag.word3 = 0U;

    fog_first[3] = stage_control->fog_near;
    fog_second[3] = stage_control->fog_far;
    LightMatrix_BuildScaled(model, light_mat, color_mat);
    Vu0_LoadFogTerms(fog_first, fog_second);

    prim_base = fog_enable_bit | 0x30004000U;

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelPartNode *part_node = &model->part_nodes[part_idx];
        ModelPartDef *part_def = &model->part_defs[part_idx];
        sceVu0FMATRIX vu0_mat;
        GfxFogSkyVertex *vert_src = (GfxFogSkyVertex *)part_def->verts;
        GfxSprProjVertex *proj_dst = GFX_FOG_SKY_SPR_PROJ_VERTS;
        s32 vert_count = (s32)part_def->vert_count;
        GfxSprStripHeader *strip;
        s32 triplet_count;
        s32 rem_verts;
        u16 strip_rem;

        Matrix_Multiply(vu0_mat, model->view_mat, part_node->mat);
        vu0_mat[3][2] = GFX_SKY_FAR_Z;
        Vu0_LoadMatrix(vu0_mat);

        for (triplet_count = vert_count / 3; triplet_count > 0; triplet_count--) {
            s32 radial_fog[3];
            s32 k;

            Vu0_ProjectToScreen3(proj_dst, proj_dst + 1, proj_dst + 2,
                                 &vert_src[0], &vert_src[1], &vert_src[2]);
            for (k = 0; k < 3; k++) {
                f32 rad_sq = (vert_src[k].x * vert_src[k].x) + (vert_src[k].y * vert_src[k].y);

                proj_dst[k].screen_y += sky_y_shift;
                radial_fog[k] = (s32)(GFX_SKY_RADIAL_FOG_BASE - (rad_sq * GFX_SKY_RADIAL_FOG_SCALE));
                gfx_clamp_sky_radial_fog_vertex(&proj_dst[k], radial_fog[k]);
            }
            vert_src += 3;
            proj_dst += 3;
        }

        for (rem_verts = vert_count % 3; rem_verts > 0; rem_verts--) {
            f32 rad_sq = (vert_src[0].x * vert_src[0].x) + (vert_src[0].y * vert_src[0].y);
            s32 radial_fog = (s32)(GFX_SKY_RADIAL_FOG_BASE - (rad_sq * GFX_SKY_RADIAL_FOG_SCALE));

            Vu0_ProjectToScreen(proj_dst, &vert_src[0]);
            gfx_clamp_sky_radial_fog_vertex(proj_dst, radial_fog);
            vert_src += 1;
            proj_dst += 1;
        }

        strip = (GfxSprStripHeader *)part_def->strips;
        strip_rem = part_def->strip_count;
        while (strip_rem != 0) {
            u16 tri_vert_count = strip->vert_count;
            s32 clip_shift = 0;
            u8 *pkt_base = spr_dma_buffers[display_context_state];
            u8 *pkt_cursor = pkt_base;
            GsAdPair *ad_pairs;
            GfxSprStripVertex *strip_vert = (GfxSprStripVertex *)(strip + 1);
            s32 qwc;

            *(GfxSprGifTag *)pkt_cursor = tex_setup_tag;
            pkt_cursor += sizeof(GfxSprGifTag);

            ad_pairs = (GsAdPair *)pkt_cursor;
            ad_pairs[0].data = strip->tex1;
            ad_pairs[0].reg = GS_REG_TEX1_1;
            ad_pairs[1].data = strip->tex0;
            ad_pairs[1].reg = GS_REG_TEX0_1;
            ad_pairs[2].data = 0;
            ad_pairs[2].reg = GS_REG_CLAMP_1;
            ad_pairs[3].data = 4;
            ad_pairs[3].reg = GFX_GS_REG_TEXCLUT;
            ad_pairs[4].data = strip->tex0;
            ad_pairs[4].reg = GS_REG_TEX2_1;
            pkt_cursor += 5 * sizeof(GsAdPair);

            strip_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
            strip_tag.word1 = ((u32)(strip->prim_flags & 0x7FFU) << 15) | prim_base;
            *(GfxSprGifTag *)pkt_cursor = strip_tag;
            pkt_cursor += sizeof(GfxSprGifTag);

            while (tri_vert_count != 0) {
                GfxSprProjVertex *proj = &GFX_FOG_SKY_SPR_PROJ_VERTS[strip_vert->vert_index];
                GfxSprTriVertex *out_vert = (GfxSprTriVertex *)pkt_cursor;

                out_vert->st_s = strip_vert->tex_u;
                out_vert->st_t = strip_vert->tex_v;
                out_vert->st_q = 1.0f;
                out_vert->rgba_r = sky_color_i.vec[0];
                out_vert->rgba_g = sky_color_i.vec[1];
                out_vert->rgba_b = sky_color_i.vec[2];
                out_vert->rgba_a = 0x80;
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
                pkt_cursor += sizeof(GfxSprTriVertex);
            }

            strip = (GfxSprStripHeader *)strip_vert;
            if (sync_pending != 0) {
                sync_pending = 0;
                sceGsSyncPath(0, 0);
            }

            qwc = (s32)(pkt_cursor - pkt_base) >> 4;
            GifDma_SendSprChain((u32)(uintptr_t)pkt_base, (u32)qwc);
            display_context_state = (display_context_state == 0);
            strip_rem -= 1;
        }
    }
}
