/* Hierarchical part matrix propagation, VIF1 model DMA submission, and scratchpad GIF sprite/quad drawers. */
#include "common.h"
#include "core/vif1_model_and_spr_draw.h"
#include "eeregs.h"
#include "gfx/gs.h"
#include "math/vu0.h"
#include <stdint.h>

static u32 *core_append_vif1_ref_packet(u32 *cursor, u32 vif_unpack, u32 qwc, u32 ref_addr) {
    *cursor++ = DMA_TAG_ID_CNT | 1U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = vif_unpack;
    *cursor++ = DMA_TAG_ID_REF | qwc;
    *cursor++ = ref_addr;
    *cursor++ = 0U;
    *cursor++ = 0U;
    return cursor;
}

static void core_flush_spr_dma_chain(u8 *pkt_end) {
    u32 buf_start = spr_dma_buffers[display_context_state];
    u32 qwc = (u32)(pkt_end - (u8 *)(uintptr_t)buf_start) >> 4;

    if (qwc != 0U) {
        GifDma_SendSprChain(buf_start, qwc);
        display_context_state = (display_context_state == 0) ? 1 : 0;
    }
}

static u8 *core_write_spr_tex_setup(CoreSprDrawWork *spr_work, u64 tex0, u64 tex0_reg, u64 tex1_reg,
                                    u64 tex2_reg, u64 clamp_reg) {
    u8 *pkt_cursor = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
    GsAdPair *ad_pairs;

    spr_work->tex_clut_tag.word0 = GIF_TAG_EOP | 2U;
    spr_work->tex_clut_tag.word1 = CORE_SPR_AD_TAG_REGS;
    spr_work->tex_clut_tag.word2 = CORE_SPR_REG_AD;
    spr_work->tex_clut_tag.word3 = 0U;

    spr_work->tex_setup_tag.word0 = GIF_TAG_EOP | 4U;
    spr_work->tex_setup_tag.word1 = CORE_SPR_AD_TAG_REGS;
    spr_work->tex_setup_tag.word2 = CORE_SPR_REG_AD;
    spr_work->tex_setup_tag.word3 = 0U;

    spr_work->pkt_cursor = pkt_cursor;
    *(CoreSprGifTag *)pkt_cursor = spr_work->tex_setup_tag;
    pkt_cursor += sizeof(CoreSprGifTag);
    spr_work->pkt_cursor = pkt_cursor;

    ad_pairs = (GsAdPair *)pkt_cursor;
    ad_pairs[0].data = 0ULL;
    ad_pairs[0].reg = 0ULL;
    ad_pairs[1].data = 0x60ULL;
    ad_pairs[1].reg = tex1_reg;
    ad_pairs[2].data = tex0;
    ad_pairs[2].reg = tex0_reg;
    ad_pairs[3].data = 0ULL;
    ad_pairs[3].reg = clamp_reg;
    pkt_cursor += 4 * sizeof(GsAdPair);
    spr_work->pkt_cursor = pkt_cursor;

    *(CoreSprGifTag *)pkt_cursor = spr_work->tex_clut_tag;
    pkt_cursor += sizeof(CoreSprGifTag);
    spr_work->pkt_cursor = pkt_cursor;

    ad_pairs = (GsAdPair *)pkt_cursor;
    ad_pairs[0].data = 4ULL;
    ad_pairs[0].reg = CORE_GS_REG_TEXCLUT;
    ad_pairs[1].data = tex0;
    ad_pairs[1].reg = tex2_reg;
    pkt_cursor += 2 * sizeof(GsAdPair);
    spr_work->pkt_cursor = pkt_cursor;

    return pkt_cursor;
}

static void core_draw_tex_sprite_with_regs(s32 *color, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim,
                                           u64 tex0_reg, u64 tex1_reg, u64 tex2_reg, u64 clamp_reg) {
    CoreSprDrawWork *spr_work = CORE_VIF1_SPR_WORK;
    u8 *pkt_cursor = core_write_spr_tex_setup(spr_work, tex0, tex0_reg, tex1_reg, tex2_reg, clamp_reg);
    s32 i;

    spr_work->prim_tag.word0 = GIF_TAG_EOP | 2U;
    spr_work->prim_tag.word1 = prim;
    spr_work->prim_tag.word2 = CORE_SPR_TEX_REGS;
    spr_work->prim_tag.word3 = 0U;

    *(CoreSprGifTag *)pkt_cursor = spr_work->prim_tag;
    pkt_cursor += sizeof(CoreSprGifTag);
    spr_work->pkt_cursor = pkt_cursor;

    for (i = 0; i < 2; i++) {
        CoreSprTexturedVertex *vtx = (CoreSprTexturedVertex *)spr_work->pkt_cursor;

        vtx->st_s = tex_uv[i * 2];
        vtx->st_t = tex_uv[i * 2 + 1];
        vtx->st_q = 1.0f;
        vtx->st_pad = 0U;
        vtx->rgba_r = color[0];
        vtx->rgba_g = color[1];
        vtx->rgba_b = color[2];
        vtx->rgba_a = color[3];
        vtx->xyz_x = verts[i].pos_x;
        vtx->xyz_y = verts[i].pos_y;
        vtx->xyz_z = verts[i].pos_z;
        vtx->xyz_f = verts[i].pad;
        spr_work->pkt_cursor += sizeof(CoreSprTexturedVertex);
    }

    core_flush_spr_dma_chain(spr_work->pkt_cursor);
}

void core_propagate_part_matrix(CoreVif1PartNode *part) {
    CoreVif1PartNode *child = part->child;

    while (child != NULL) {
        Matrix_Multiply(child->mat, part->mat, child->mat);
        child = child->sibling;
    }
}

void core_send_vif1_lit_model_packet(u8 *packet_end, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat,
                                     sceVu0FMATRIX color_mat, f32 *extra_a, f32 *extra_b, void *slot) {
    u32 *cursor = core_vif1_lit_packet_buf;

    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_VIEW, 4U, (u32)(uintptr_t)view_mat);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_LIGHT, 4U, (u32)(uintptr_t)light_mat);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_COLOR, 4U, (u32)(uintptr_t)color_mat);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_EXTRA_A, 1U, (u32)(uintptr_t)extra_a);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_EXTRA_B, 1U, (u32)(uintptr_t)extra_b);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_FOG, 1U,
                                         (u32)(uintptr_t)stage_control->fog_vec);
    *cursor++ = CORE_VIF1_DMA_CALL;
    *cursor++ = (u32)(uintptr_t)packet_end;
    *cursor++ = 0U;
    *cursor = 0U;

    while ((*D1_CHCR & D_CHCR_STR) != 0) {
    }
    gfx_bind_omd_part_matrices(slot);
    FlushCache(0);
    *D1_MADR = 0;
    *D1_TADR = (s32)(uintptr_t)core_vif1_lit_packet_buf;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

void core_send_vif1_model_packet(u8 *packet_end, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, void *slot) {
    u32 *cursor = core_vif1_model_packet_buf;
    f32 *fog_dst;
    s32 i;

    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_VIEW, 4U, (u32)(uintptr_t)&world_view_matrix);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_LIGHT, 4U, (u32)(uintptr_t)light_mat);
    cursor = core_append_vif1_ref_packet(cursor, CORE_VIF1_UNPACK_COLOR, 4U, (u32)(uintptr_t)color_mat);

    *cursor++ = DMA_TAG_ID_CNT | 2U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = 0U;
    *cursor++ = CORE_VIF1_UNPACK_FOG;
    fog_dst = (f32 *)cursor;
    for (i = 0; i < 4; i++) {
        fog_dst[i] = stage_default_fog_terms[i];
    }
    cursor += 4;

    *cursor++ = CORE_VIF1_DMA_CALL;
    *cursor++ = (u32)(uintptr_t)packet_end;
    *cursor++ = 0U;
    *cursor = 0U;

    while ((*D1_CHCR & D_CHCR_STR) != 0) {
    }
    gfx_bind_omd_part_matrices(slot);
    FlushCache(0);
    *D1_TADR = (s32)(uintptr_t)core_vif1_model_packet_buf;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

void core_draw_tex_sprite_ctx1(s32 *color, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    core_draw_tex_sprite_with_regs(color, verts, tex0, tex_uv, prim, GS_REG_TEX0_1, GS_REG_TEX1_1,
                                   GS_REG_TEX2_1, GS_REG_CLAMP_1);
}

void core_draw_tex_sprite_ctx2(s32 *color, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    core_draw_tex_sprite_with_regs(color, verts, tex0, tex_uv, prim, 0x07ULL, GS_REG_TEX1_2,
                                   GS_REG_TEX2_2, 0x09ULL);
}

void core_draw_flat_screen_prim(s32 *color, CoreSprVertex *verts, u32 prim) {
    CoreSprDrawWork *spr_work = CORE_VIF1_SPR_WORK;
    u8 *pkt_cursor = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
    s32 i;

    spr_work->line_pkt_cursor = pkt_cursor;
    spr_work->prim_tag.word0 = GIF_TAG_EOP | 2U;
    spr_work->prim_tag.word1 = prim;
    spr_work->prim_tag.word2 = CORE_SPR_FLAT_REGS;
    spr_work->prim_tag.word3 = 0U;

    *(CoreSprGifTag *)pkt_cursor = spr_work->prim_tag;
    spr_work->line_pkt_cursor += sizeof(CoreSprGifTag);

    for (i = 0; i < 2; i++) {
        CoreSprFlatVertex *vtx = (CoreSprFlatVertex *)spr_work->line_pkt_cursor;

        vtx->rgba_r = color[0];
        vtx->rgba_g = color[1];
        vtx->rgba_b = color[2];
        vtx->rgba_a = color[3];
        vtx->xyz_x = verts[i].pos_x;
        vtx->xyz_y = verts[i].pos_y;
        vtx->xyz_z = verts[i].pos_z;
        vtx->xyz_f = verts[i].pad;
        spr_work->line_pkt_cursor += sizeof(CoreSprFlatVertex);
    }

    core_flush_spr_dma_chain(spr_work->line_pkt_cursor);
}

void core_draw_tex_quad_rgba(s32 *colors, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    CoreSprDrawWork *spr_work = CORE_VIF1_SPR_WORK;
    u8 *pkt_cursor = core_write_spr_tex_setup(spr_work, tex0, GS_REG_TEX0_1, GS_REG_TEX1_1,
                                              GS_REG_TEX2_1, GS_REG_CLAMP_1);
    s32 i;

    spr_work->prim_tag.word0 = GIF_TAG_EOP | 4U;
    spr_work->prim_tag.word1 = prim;
    spr_work->prim_tag.word2 = CORE_SPR_TEX_REGS;
    spr_work->prim_tag.word3 = 0U;

    *(CoreSprGifTag *)pkt_cursor = spr_work->prim_tag;
    spr_work->pkt_cursor = pkt_cursor + sizeof(CoreSprGifTag);

    for (i = 0; i < 4; i++) {
        CoreSprTexturedVertex *vtx = (CoreSprTexturedVertex *)spr_work->pkt_cursor;

        vtx->st_s = (i & 1) ? tex_uv[2] : tex_uv[0];
        vtx->st_t = (i >= 2) ? tex_uv[3] : tex_uv[1];
        vtx->st_q = 1.0f;
        vtx->st_pad = 0U;
        vtx->rgba_r = colors[i * 4 + 0];
        vtx->rgba_g = colors[i * 4 + 1];
        vtx->rgba_b = colors[i * 4 + 2];
        vtx->rgba_a = colors[i * 4 + 3];
        vtx->xyz_x = verts[i].pos_x;
        vtx->xyz_y = verts[i].pos_y;
        vtx->xyz_z = verts[i].pos_z;
        vtx->xyz_f = verts[i].pad;
        spr_work->pkt_cursor += sizeof(CoreSprTexturedVertex);
    }

    core_flush_spr_dma_chain(spr_work->pkt_cursor);
}
