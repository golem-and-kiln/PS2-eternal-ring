/* Model TP2/OMD/OP2/HMD mesh stream binding, VRAM texture bank sync, and SPR triangle draw. */
#include "common.h"
#include "eeregs.h"
#include "core/display.h"
#include "core/memory.h"
#include "gfx/gs.h"
#include "gfx/model_mesh_bind.h"

static void gfx_copy_part_xform(ModelPartNode *part_node, const ModelPartDef *part_def) {
    *(Uint128 *)part_node->pos = part_def->pos;
    *(Uint128 *)part_node->rot = part_def->rot;
    *(Uint128 *)part_node->scale = part_def->scale;
}

static u8 *gfx_bind_part_streams(ModelPartDef *part_def, u8 *cursor) {
    u16 strip_rem;

    part_def->strips = (ModelStripHeader *)cursor;
    if (part_def->strip_count != 0) {
        strip_rem = part_def->strip_count;
        do {
            ModelStripHeader *strip = (ModelStripHeader *)cursor;
            strip_rem -= 1;
            cursor += sizeof(ModelStripHeader) + (strip->tri_count << 5);
        } while (strip_rem != 0);
    }
    part_def->verts = cursor;
    cursor += part_def->vert_count * 0x10;
    part_def->norms = cursor;
    cursor += part_def->norm_count * 0x10;
    return cursor;
}

static void gfx_init_omd_part_matrices(ModelInstance *model) {
    s32 i;

    for (i = 0; i < (s32)model->part_count; i++) {
        ModelPartDef *part_def = &model->part_defs[i];
        ModelPartNode *part_node = &model->part_nodes[i];
        gfx_copy_part_xform(part_node, part_def);
        ModelXform_BuildPartMatrix(model, part_node, part_node->mat);
    }
}

u8 *gfx_bind_tp2_model(u8 *data, ModelInstance *model, s32 skip_alloc) {
    GfxModelPackHeader *header = (GfxModelPackHeader *)data;
    u16 count = header->part_count;
    u8 *cursor = data + sizeof(GfxModelPackHeader);
    s32 i;

    model->mesh_count = count;
    model->part_count = count;
    if (skip_alloc == 0) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }
    model->part_defs = (ModelPartDef *)cursor;
    cursor += model->part_count * sizeof(ModelPartDef);
    for (i = 0; i < (s32)model->mesh_count; i++) {
        ModelPartDef *part_def = &model->part_defs[i];
        if (skip_alloc == 0) {
            gfx_copy_part_xform(&model->part_nodes[i], part_def);
        }
        cursor = gfx_bind_part_streams(part_def, cursor);
    }
    return cursor;
}

u8 *gfx_bind_tp2_model_with_arena(u8 *data, ModelInstance *model, u8 **arena_ptr) {
    GfxModelPackHeader *header = (GfxModelPackHeader *)data;
    u16 count = header->part_count;
    u8 *cursor = data + sizeof(GfxModelPackHeader);
    s32 i;

    model->mesh_count = count;
    model->part_count = count;
    *arena_ptr = Model_AllocPartNodes(*arena_ptr, model);
    model->part_defs = (ModelPartDef *)cursor;
    cursor += model->part_count * sizeof(ModelPartDef);
    for (i = 0; i < (s32)model->mesh_count; i++) {
        ModelPartDef *part_def = &model->part_defs[i];
        gfx_copy_part_xform(&model->part_nodes[i], part_def);
        cursor = gfx_bind_part_streams(part_def, cursor);
    }
    return cursor;
}

u8 *gfx_bind_omd_model(u8 *data, ModelInstance *model, s32 skip_alloc) {
    ModelOmdHeader *header = (ModelOmdHeader *)data;
    u16 count = header->part_count;
    u8 *cursor;

    model->mesh_count = count;
    model->part_count = count;
    if (skip_alloc == 0) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }
    cursor = data + sizeof(ModelOmdHeader);
    model->omd_slots = (ModelOmdSlot *)cursor;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    model->part_defs = (ModelPartDef *)cursor;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->omd_packet_end = cursor;
    if (skip_alloc == 0 && model->part_count != 0) {
        gfx_init_omd_part_matrices(model);
    }
    return data + header->total_size;
}

u8 *gfx_bind_omd_model_shared_parts(u8 *data, ModelInstance *model, s32 skip_alloc) {
    ModelOmdHeader *header = (ModelOmdHeader *)data;
    u16 count = header->part_count;
    u8 *cursor;

    model->mesh_count = count;
    model->part_count = count;
    if (skip_alloc == 0) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }
    cursor = data + sizeof(ModelOmdHeader);
    model->omd_slots = (ModelOmdSlot *)cursor;
    model->render_flags |= 0x8000;
    cursor += model->part_count * (sizeof(ModelOmdSlot) + sizeof(ModelPartDef));
    model->omd_packet_end = cursor;
    if (skip_alloc == 0 && model->part_count != 0) {
        gfx_init_omd_part_matrices(model);
    }
    return data + header->total_size;
}

u8 *gfx_bind_op2_model(u8 *data, ModelInstance *model) {
    GfxModelPackHeader *header = (GfxModelPackHeader *)data;
    u16 count = header->part_count;
    u8 *cursor = data + sizeof(GfxModelPackHeader);
    s32 i;

    model->part_count = count;
    model->mesh_count = count;
    model->part_defs = (ModelPartDef *)cursor;
    cursor += count * sizeof(ModelPartDef);
    for (i = 0; i < (s32)count; i++) {
        cursor = gfx_bind_part_streams(&model->part_defs[i], cursor);
    }
    model->op2_extra = cursor;
    model->render_flags |= 0x4000;
    return cursor + (model->part_count * 0x10);
}

u8 *gfx_bind_hmd_model(u8 *data, ModelInstance *model) {
    ModelHmdHeader *hmd = (ModelHmdHeader *)data;
    u32 group_count = hmd->group_count;
    u8 *cursor = data + sizeof(ModelHmdHeader);
    u32 i;

    model->hmd_data = hmd;
    hmd->groups_ptr = cursor;
    for (i = 0; i < group_count; i++) {
        GfxHmdGroupHeader *group = (GfxHmdGroupHeader *)cursor;
        u16 entry_count = group->entry_count;
        GfxHmdGroupEntry *entry = (GfxHmdGroupEntry *)(group + 1);
        cursor += sizeof(GfxHmdGroupHeader);
        if (entry_count != 0) {
            u16 remaining = entry_count;
            do {
                remaining -= 1;
                entry->spr_addr = (entry->spr_addr << 4) + GFX_HMD_SPR_PTR_BASE;
                entry += 1;
            } while (remaining != 0);
        }
        cursor += entry_count * sizeof(GfxHmdGroupEntry);
    }
    model->hmd_data->tail_ptr = cursor;
    return cursor + (model->hmd_data->tail_count * 0x10);
}

void gfx_sync_model_tex_vram_bank(ModelInstance *model) {
    GfxSprWork *spr_work = GFX_SPR_WORK;
    s32 tbp_delta;
    s32 cbp_delta;
    s32 i;

    if (gfx_tex_vram_alt_bank != 0) {
        if (model->tex_bank_shifted == 0) {
            tbp_delta = 0x100;
            cbp_delta = 0x20;
            model->tex_bank_shifted = 1;
        } else {
            tbp_delta = 0;
            cbp_delta = 0;
        }
    } else {
        if (model->tex_bank_shifted != 0) {
            tbp_delta = -0x100;
            cbp_delta = -0x20;
            model->tex_bank_shifted = 0;
        } else {
            tbp_delta = 0;
            cbp_delta = 0;
        }
    }

    for (i = 0; i < (s32)model->part_count; i++) {
        u16 part_index;
        ModelPartDef *part_def;
        ModelStripHeader *strip;
        u16 strip_rem;

        if ((model->render_flags & 1) != 0) {
            ModelAnimState *anim = model->anim;
            ModelAnimEntry *track = anim->tracks[anim->active_slot];
            part_index = track[i].part_index;
            if (part_index == 0xFFFF) {
                continue;
            }
        } else {
            part_index = (u16)i;
        }

        part_def = &model->part_defs[part_index];
        strip = part_def->strips;
        spr_work->active_part = part_def;
        strip_rem = part_def->strip_count;
        do {
            u16 tri_count = strip->tri_count;
            strip->tex0.tbp0 = (u64)(((s32)strip->tex0.tbp0 + tbp_delta) & 0x3FFF);
            strip->tex0.cbp = (u64)(((s32)strip->tex0.cbp + cbp_delta) & 0x3FFF);
            strip_rem -= 1;
            strip += 1 + tri_count;
        } while (strip_rem != 0);
    }
}

void gfx_draw_textured_tri_spr(s32 *colors, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GfxSprWork *spr_work = GFX_SPR_WORK;
    u8 *base_ptr = spr_dma_buffers[display_context_state];
    GsAdPair *ad_pairs;
    s32 i;
    s32 qwc;

    spr_work->tex_clut_tag.word0 = 0x8002;
    spr_work->tex_clut_tag.word1 = 0x10004000;
    spr_work->tex_clut_tag.word2 = 0xE;
    spr_work->tex_clut_tag.word3 = 0;

    spr_work->tex_setup_tag.word0 = 0x8004;
    spr_work->tex_setup_tag.word1 = 0x10004000;
    spr_work->tex_setup_tag.word2 = 0xE;
    spr_work->tex_setup_tag.word3 = 0;

    spr_work->pkt_cursor = base_ptr;
    *(GfxSprGifTag *)spr_work->pkt_cursor = spr_work->tex_setup_tag;
    spr_work->pkt_cursor += sizeof(GfxSprGifTag);

    ad_pairs = (GsAdPair *)spr_work->pkt_cursor;
    ad_pairs[0].data = 0;
    ad_pairs[0].reg = GS_REG_PRIM;
    ad_pairs[1].data = 0x60;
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
    ad_pairs[0].reg = 0x1C;
    ad_pairs[1].data = tex0;
    ad_pairs[1].reg = GS_REG_TEX2_1;
    spr_work->pkt_cursor += 2 * sizeof(GsAdPair);

    spr_work->prim_tag.word0 = 0x8003;
    spr_work->prim_tag.word1 = prim;
    spr_work->prim_tag.word2 = 0x412;
    spr_work->prim_tag.word3 = 0;

    *(GfxSprGifTag *)spr_work->pkt_cursor = spr_work->prim_tag;
    spr_work->pkt_cursor += sizeof(GfxSprGifTag);

    for (i = 0; i < 3; i++) {
        GfxSprTriVertex *vtx = (GfxSprTriVertex *)spr_work->pkt_cursor;
        spr_work->pkt_cursor += sizeof(GfxSprTriVertex);
        vtx->st_s = tex_uv[0];
        vtx->st_t = tex_uv[1];
        vtx->st_q = 1.0f;
        vtx->st_pad = 0;
        vtx->rgba_r = colors[0];
        vtx->rgba_g = colors[1];
        vtx->rgba_b = colors[2];
        vtx->rgba_a = colors[3];
        vtx->xyz_x = verts->pos_x;
        vtx->xyz_y = verts->pos_y;
        vtx->xyz_z = verts->pos_z;
        vtx->xyz_f = verts->pad;
        tex_uv += 4;
        verts += 1;
        colors += 4;
    }

    qwc = (s32)(spr_work->pkt_cursor - base_ptr) >> 4;
    if (qwc != 0) {
        GifDma_SendSprChain((u32)(u64)base_ptr, (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}
