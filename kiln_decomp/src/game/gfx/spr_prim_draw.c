/* Scratchpad GIF primitive, world line, textured sprite, and model strip drawers. */
#include "common.h"
#include "eeregs.h"
#include "core/display.h"
#include "gfx/gs.h"
#include "gfx/model_matrix.h"
#include "gfx/model_mesh_bind.h"
#include "gfx/spr_prim_draw.h"
#include "math/vu0.h"
#include <stdint.h>

static void gfx_mark_projected_clip_flag(GfxSprProjVertex *proj) {
    if (proj->screen_z > 0xFFFFFFU ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        proj->clip_flags |= 0x8000U;
    }
}

static void gfx_draw_model_strips_with_mask(ModelInstance *model, void *color, u32 prim_mask) {
    GfxSprDrawWork *spr_work = GFX_SPR_DRAW_WORK;
    s32 color_int[4];
    GfxSprGifTag strip_tag;
    s32 part_idx;

    Vector_ToInt(color_int, color);
    strip_tag.word2 = 0x412;
    strip_tag.word3 = 0;

    spr_work->tex_setup_tag.word0 = 0x8003;
    spr_work->tex_setup_tag.word1 = 0x10004000;
    spr_work->tex_setup_tag.word2 = 0xE;
    spr_work->tex_setup_tag.word3 = 0;

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelPartNode *part_node = &model->part_nodes[part_idx];
        ModelPartDef *part_def;
        ModelPartDef *active_part;
        u8 *vert_src;
        GfxSprProjVertex *proj_dst;
        GfxSprStripHeader *strip;
        s32 triplet_count;
        s32 rem;
        u16 strip_rem;

        if (part_node->hidden != 0) {
            continue;
        }

        part_def = &model->part_defs[part_idx];
        spr_work->active_part = part_def;
        Matrix_Multiply(spr_work->vu0_mat, model->view_mat, part_node->mat);
        Vu0_LoadMatrix(spr_work->vu0_mat);

        active_part = spr_work->active_part;
        spr_work->vert_count = (s32)active_part->vert_count;
        spr_work->norm_count = (s32)active_part->norm_count;
        vert_src = (u8 *)active_part->verts;
        proj_dst = model_proj_vert_buf;

        for (triplet_count = spr_work->vert_count / 3; triplet_count > 0; triplet_count--) {
            Vu0_ProjectToScreen3(proj_dst, proj_dst + 1, proj_dst + 2,
                                 vert_src, vert_src + 0x10, vert_src + 0x20);
            gfx_mark_projected_clip_flag(&proj_dst[0]);
            gfx_mark_projected_clip_flag(&proj_dst[1]);
            gfx_mark_projected_clip_flag(&proj_dst[2]);
            vert_src += 0x30;
            proj_dst += 3;
        }

        for (rem = spr_work->vert_count % 3; rem > 0; rem--) {
            Vu0_ProjectToScreen(proj_dst, vert_src);
            gfx_mark_projected_clip_flag(proj_dst);
            vert_src += 0x10;
            proj_dst += 1;
        }

        active_part = spr_work->active_part;
        strip = (GfxSprStripHeader *)active_part->strips;
        strip_rem = active_part->strip_count;
        while (strip_rem != 0) {
            u16 tri_vert_count = strip->vert_count;
            s32 clip_shift = 0;
            u8 *base_ptr = spr_dma_buffers[display_context_state];
            u8 *pkt_cursor = base_ptr;
            GfxSprStripVertex *strip_vert = (GfxSprStripVertex *)(strip + 1);
            s32 qwc;

            if (gfx_spr_cached_tex0 != strip->tex0) {
                GsAdPair *ad_pairs;

                *(GfxSprGifTag *)pkt_cursor = spr_work->tex_setup_tag;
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
            strip_tag.word1 = ((((u32)(strip->prim_flags & 0x7FFU) << 15) | 0x30004000U) & prim_mask) | 0x01000000U;
            *(GfxSprGifTag *)pkt_cursor = strip_tag;
            pkt_cursor += sizeof(GfxSprGifTag);

            while (tri_vert_count != 0) {
                GfxSprProjVertex *proj = &model_proj_vert_buf[strip_vert->vert_index];
                GfxSprTriVertex *out_vert = (GfxSprTriVertex *)pkt_cursor;

                out_vert->st_s = strip_vert->tex_u;
                out_vert->st_t = strip_vert->tex_v;
                out_vert->st_q = 1.0f;
                out_vert->st_pad = 0;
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
            qwc = (s32)(pkt_cursor - base_ptr) >> 4;
            GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)qwc);
            display_context_state = (display_context_state == 0);
            strip_rem -= 1;
        }
    }
}

void gfx_draw_flat_screen_prim(s32 *color, SpriteVertex *verts, u32 prim) {
    GfxSprDrawWork *spr_work = GFX_SPR_DRAW_WORK;
    u8 *base_ptr = spr_dma_buffers[display_context_state];
    s32 i;
    s32 qwc;

    spr_work->prim_tag.word0 = 0x8002;
    spr_work->prim_tag.word1 = prim;
    spr_work->prim_tag.word2 = 0x41;
    spr_work->prim_tag.word3 = 0;

    spr_work->line_pkt_cursor = base_ptr;
    *(GfxSprGifTag *)spr_work->line_pkt_cursor = spr_work->prim_tag;
    spr_work->line_pkt_cursor += sizeof(GfxSprGifTag);

    for (i = 0; i < 2; i++) {
        GfxSprFlatVertex *out_vert = (GfxSprFlatVertex *)spr_work->line_pkt_cursor;

        out_vert->rgba_r = color[0];
        out_vert->rgba_g = color[1];
        out_vert->rgba_b = color[2];
        out_vert->rgba_a = color[3];
        out_vert->xyz_x = verts[i].pos_x;
        out_vert->xyz_y = verts[i].pos_y;
        out_vert->xyz_z = verts[i].pos_z;
        out_vert->xyz_f = verts[i].pad;
        spr_work->line_pkt_cursor += sizeof(GfxSprFlatVertex);
    }

    qwc = (s32)(spr_work->line_pkt_cursor - base_ptr) >> 4;
    if (qwc != 0) {
        GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}

void gfx_draw_world_line(void *point0, void *point1, s32 *color0, s32 *color1, s32 z_bias) {
    GfxSprDrawWork *spr_work = GFX_SPR_DRAW_WORK;
    SpriteVertex screen_pts[2];
    u8 *base_ptr = spr_dma_buffers[display_context_state];
    s32 i;
    s32 qwc;

    spr_work->line_pkt_cursor = base_ptr;
    Vu0_LoadMatrix(&world_view_matrix);
    Vu0_ProjectToScreen(&screen_pts[0], point0);
    Vu0_ProjectToScreen(&screen_pts[1], point1);

    spr_work->prim_tag.word0 = 0x8002;
    spr_work->prim_tag.word1 = 0x2000C000U;
    spr_work->prim_tag.word2 = 0x41;
    spr_work->prim_tag.word3 = 0;

    if (z_bias == -1) {
        z_bias = 0x61A80;
    }

    *(GfxSprGifTag *)spr_work->line_pkt_cursor = spr_work->prim_tag;
    spr_work->line_pkt_cursor += sizeof(GfxSprGifTag);

    for (i = 0; i < 2; i++) {
        GfxSprFlatVertex *out_vert = (GfxSprFlatVertex *)spr_work->line_pkt_cursor;
        const s32 *vert_color = (i == 0) ? color0 : color1;

        out_vert->rgba_r = vert_color[0];
        out_vert->rgba_g = vert_color[1];
        out_vert->rgba_b = vert_color[2];
        out_vert->rgba_a = vert_color[3];
        out_vert->xyz_x = screen_pts[i].pos_x;
        out_vert->xyz_y = screen_pts[i].pos_y;
        out_vert->xyz_z = screen_pts[i].pos_z + z_bias;
        out_vert->xyz_f = screen_pts[i].pad;
        spr_work->line_pkt_cursor += sizeof(GfxSprFlatVertex);
    }

    qwc = (s32)(spr_work->line_pkt_cursor - base_ptr) >> 4;
    if (qwc != 0) {
        GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}

void gfx_draw_textured_sprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GfxSprDrawWork *spr_work = GFX_SPR_DRAW_WORK;
    u8 *base_ptr = spr_dma_buffers[display_context_state];
    GsAdPair *ad_pairs;
    s32 i;
    s32 qwc;

    spr_work->pkt_cursor = base_ptr;
    spr_work->tex_setup_tag.word0 = 0x8004;
    spr_work->tex_setup_tag.word1 = 0x10004000;
    spr_work->tex_setup_tag.word2 = 0xE;
    spr_work->tex_setup_tag.word3 = 0;

    spr_work->tex_clut_tag.word0 = 0x8002;
    spr_work->tex_clut_tag.word1 = 0x10004000;
    spr_work->tex_clut_tag.word2 = 0xE;
    spr_work->tex_clut_tag.word3 = 0;

    *(GfxSprGifTag *)spr_work->pkt_cursor = spr_work->tex_setup_tag;
    spr_work->pkt_cursor += sizeof(GfxSprGifTag);

    ad_pairs = (GsAdPair *)spr_work->pkt_cursor;
    ad_pairs[0].data = 0;
    ad_pairs[0].reg = GS_REG_PRIM;
    ad_pairs[1].data = 0;
    ad_pairs[1].reg = GS_REG_TEX1_1;
    ad_pairs[2].data = tex0;
    ad_pairs[2].reg = GS_REG_TEX0_1;
    ad_pairs[3].data = 0;
    ad_pairs[3].reg = GS_REG_CLAMP_1;
    spr_work->pkt_cursor += 4 * sizeof(GsAdPair);

    *(GfxSprGifTag *)spr_work->pkt_cursor = spr_work->tex_clut_tag;
    spr_work->pkt_cursor += sizeof(GfxSprGifTag);

    ad_pairs = (GsAdPair *)spr_work->pkt_cursor;
    ad_pairs[0].data = 4;
    ad_pairs[0].reg = GFX_GS_REG_TEXCLUT;
    ad_pairs[1].data = tex0;
    ad_pairs[1].reg = GS_REG_TEX2_1;
    spr_work->pkt_cursor += 2 * sizeof(GsAdPair);

    spr_work->prim_tag.word0 = 0x8002;
    spr_work->prim_tag.word1 = prim;
    spr_work->prim_tag.word2 = 0x412;
    spr_work->prim_tag.word3 = 0;

    *(GfxSprGifTag *)spr_work->pkt_cursor = spr_work->prim_tag;
    spr_work->pkt_cursor += sizeof(GfxSprGifTag);

    for (i = 0; i < 2; i++) {
        GfxSprTriVertex *out_vert = (GfxSprTriVertex *)spr_work->pkt_cursor;

        out_vert->st_s = tex_uv[0];
        out_vert->st_t = tex_uv[1];
        out_vert->st_q = 1.0f;
        out_vert->st_pad = 0;
        out_vert->rgba_r = color[0];
        out_vert->rgba_g = color[1];
        out_vert->rgba_b = color[2];
        out_vert->rgba_a = color[3];
        out_vert->xyz_x = verts[i].pos_x;
        out_vert->xyz_y = verts[i].pos_y;
        out_vert->xyz_z = verts[i].pos_z;
        out_vert->xyz_f = verts[i].pad;
        tex_uv += 2;
        spr_work->pkt_cursor += sizeof(GfxSprTriVertex);
    }

    qwc = (s32)(spr_work->pkt_cursor - base_ptr) >> 4;
    if (qwc != 0) {
        GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}

void gfx_draw_model_strips(ModelInstance *model, void *color) {
    gfx_draw_model_strips_with_mask(model, color, 0xFFEFFFFFU);
}

void gfx_draw_model_strips_opaque(ModelInstance *model, void *color) {
    gfx_draw_model_strips_with_mask(model, color, 0xFFCFFFFFU);
}
