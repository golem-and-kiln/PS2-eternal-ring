/* GS texture table slot VRAM caching and model keyframe animation clip binding/playback. */
#include "common.h"
#include "eeregs.h"
#include "core/memory.h"
#include "gfx/model_load.h"
#include "gfx/texture.h"
#include "gfx/vram_backup.h"
#include "gfx/tex_slot_anim.h"

static u8 *gfx_align_and_alloc_anim_state(GfxAnimModelInstance *model, u8 **arena_cursor) {
    u8 *cursor = *arena_cursor;
    u32 unaligned = (u32)(u64)cursor & 0xFU;

    if (unaligned != 0) {
        cursor += 0x10 - unaligned;
    }
    model->anim = (GfxAnimState *)cursor;
    Memory_ZeroWords(cursor, sizeof(GfxAnimState) / sizeof(u32));
    *arena_cursor = cursor + sizeof(GfxAnimState);
    return *arena_cursor;
}

static void gfx_remap_op2_bones(GfxAnimModelInstance *model, GfxAnimTrackEntry *tracks, u16 remap_count) {
    u32 i;
    s32 track_idx;
    u16 bone_id;

    for (i = 0; i < remap_count; i++) {
        GfxAnimOp2RemapEntry *remap = &model->op2_extra[i];

        if (remap->resolved != 0) {
            continue;
        }
        for (track_idx = 0; track_idx < (s32)model->part_count; track_idx++) {
            bone_id = tracks[track_idx].bone_id;
            if ((bone_id != GFX_ANIM_BONE_NONE) && ((s32)bone_id == remap->target_id)) {
                remap->resolved = 1;
                remap->target_id = (s32)tracks[track_idx].part_index;
                break;
            }
        }
    }
}

static u8 *gfx_bind_anim_tracks(u8 *data, GfxAnimModelInstance *model, s32 relocate_keyframes, s32 relocate_links,
                                s32 require_keyframes, s32 clear_missing_links) {
    GfxAnimState *anim = model->anim;
    GfxAnimTrackEntry *tracks = (GfxAnimTrackEntry *)(data + sizeof(GfxAnimClipHeader));
    GfxAnimPartNode *nodes = model->part_nodes;
    u8 *cursor = (u8 *)tracks + ((u32)model->part_count << 6);
    s32 part_idx;

    anim->tracks[anim->active_slot] = tracks;
    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        GfxAnimTrackEntry *track = &tracks[part_idx];
        GfxAnimPartNode *node = &nodes[part_idx];

        node->keyframe_index = 0;
        if ((relocate_keyframes != 0) && (track->keyframes.offset != 0)) {
            track->keyframes.frames = (GfxAnimKeyframe *)(data + track->keyframes.offset);
        }
        if (track->parent.offset != 0) {
            node->parent = &nodes[(track->parent.offset - sizeof(GfxAnimClipHeader)) >> 6];
            if (relocate_links != 0) {
                track->parent.target = data + track->parent.offset;
            }
        } else if (clear_missing_links != 0) {
            node->parent = NULL;
        }
        if (track->sibling.offset != 0) {
            node->sibling = &nodes[(track->sibling.offset - sizeof(GfxAnimClipHeader)) >> 6];
            if (relocate_links != 0) {
                track->sibling.target = data + track->sibling.offset;
            }
        } else if (clear_missing_links != 0) {
            node->sibling = NULL;
        }
        if ((require_keyframes != 0) || (track->keyframes.offset != 0)) {
            GfxAnimKeyframe *first_frame = track->keyframes.frames;

            node->pos = first_frame->pos;
            node->rot = first_frame->rot;
            node->scale = first_frame->scale;
        }
        node->part_index = track->part_index;
        cursor += (u32)track->keyframe_count << 7;
    }
    return cursor;
}

static void gfx_init_anim_slot(u8 *data, GfxAnimModelInstance *model) {
    GfxAnimState *anim = model->anim;
    GfxAnimClipHeader *clip = (GfxAnimClipHeader *)data;
    u8 slot = anim->slot_count;

    anim->frame_timer = 0;
    anim->active_slot = slot;
    anim->slot_count = (u8)(slot + 1);
    model->render_flags |= GFX_ANIM_FLAG_ACTIVE;
    anim->clips[slot] = clip;
    model->part_count = clip->track_count;
}

void Texture_UploadTableAll(char *base) {
    TextureTableHeader *header = (TextureTableHeader *)base;
    TextureTableEntry *entries = (TextureTableEntry *)(base + sizeof(TextureTableHeader));
    u32 i;

    for (i = 0; i < header->entry_count; i++) {
        Texture_UploadChunk(base + entries[i].offset, 1);
    }
}

void gfx_cache_texture_table_slot(void *base, s32 slot) {
    VramGsStoreImage store_img;
    VramGsLoadImage load_img;

    sceGsSetDefStoreImage(&store_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, (void *)EE_SPR_BASE);
    sceGsSetDefStoreImage(&store_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, stage_asset_buf_a + 0x40000);

    Texture_UploadTableAll((char *)base);

    sceGsSetDefStoreImage(&store_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, gfx_tex_slot_clut_cache + (slot << 13));
    sceGsSetDefStoreImage(&store_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, gfx_tex_slot_pixel_cache + (slot << 16));

    sceGsSetDefLoadImage(&load_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, (const void *)EE_SPR_BASE);
    sceGsSetDefLoadImage(&load_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, stage_asset_buf_a + 0x40000);
}

u8 *gfx_bind_anim_clip(u8 *data, GfxAnimModelInstance *model, s32 relocate) {
    u8 *end_cursor;

    gfx_init_anim_slot(data, model);
    if (model->part_nodes == NULL) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, (ModelInstance *)model);
    }
    end_cursor = gfx_bind_anim_tracks(data, model, relocate, 0, 1, 1);
    if (model->render_flags & GFX_ANIM_FLAG_OP2_REMAP) {
        gfx_remap_op2_bones(model, model->anim->tracks[model->anim->active_slot], model->mesh_count);
    }
    return end_cursor;
}

u8 *gfx_alloc_and_bind_anim_clip(u8 *data, GfxAnimModelInstance *model, u8 **arena_cursor) {
    u8 *end_cursor;

    gfx_align_and_alloc_anim_state(model, arena_cursor);
    gfx_init_anim_slot(data, model);
    *arena_cursor = Model_AllocPartNodes(*arena_cursor, (ModelInstance *)model);
    end_cursor = gfx_bind_anim_tracks(data, model, 1, 0, 1, 1);
    gfx_remap_op2_bones(model, model->anim->tracks[model->anim->active_slot], model->mesh_count);
    return end_cursor;
}

u8 *gfx_bind_anim_pack(u8 *data, GfxAnimModelInstance *model, s32 relocate) {
    GfxAnimPackHeader *pack = (GfxAnimPackHeader *)data;
    u8 *cursor = data + sizeof(GfxAnimPackHeader) + (pack->clip_count * sizeof(GfxAnimPackEntry));
    u32 i;

    gfx_align_and_alloc_anim_state(model, &memory_arena->tail_base);
    for (i = 0; i < pack->clip_count; i++) {
        cursor = gfx_bind_anim_clip(cursor, model, relocate);
    }
    return cursor;
}

u8 *gfx_bind_static_anim_clip(u8 *data, GfxAnimModelInstance *model) {
    u16 prev_part_count = model->part_count;
    u8 *end_cursor;

    model->part_nodes = gfx_static_anim_part_nodes;
    gfx_init_anim_slot(data, model);
    end_cursor = gfx_bind_anim_tracks(data, model, 1, 1, 0, 0);
    if (model->render_flags & GFX_ANIM_FLAG_OP2_REMAP) {
        gfx_remap_op2_bones(model, model->anim->tracks[model->anim->active_slot], prev_part_count);
    }
    return end_cursor;
}

void gfx_update_model_anim(GfxAnimModelInstance *model) {
    GfxAnimState *anim = model->anim;
    u8 active_slot = anim->active_slot;
    GfxAnimTrackEntry *tracks = anim->tracks[active_slot];
    GfxAnimClipHeader *clip = anim->clips[active_slot];
    s32 part_idx;
    u16 next_frame;

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        GfxAnimPartNode *node = &model->part_nodes[part_idx];
        GfxAnimTrackEntry *track = &tracks[part_idx];
        s32 kf_idx;
        s32 kf_count;
        GfxAnimKeyframe *kf_list;

        if ((node->skip_anim != 0) || (track->keyframe_count == 0)) {
            continue;
        }
        kf_idx = node->keyframe_index;
        kf_count = (s32)track->keyframe_count;
        kf_list = track->keyframes.frames;
        while ((kf_idx < kf_count) && ((u16)anim->frame_timer >= kf_list[kf_idx].frame)) {
            kf_idx++;
        }
        if (kf_idx == kf_count) {
            node->keyframe_index = 0;
        } else if (kf_idx != 0) {
            GfxAnimKeyframe *prev_kf = &kf_list[kf_idx - 1];
            GfxAnimKeyframe *next_kf = &kf_list[kf_idx];
            f32 blend_t = (f32)(s32)(anim->frame_timer - prev_kf->frame) / (f32)(s32)prev_kf->duration;

            node->keyframe_index = kf_idx - 1;
            tex_ops_a_hermite_blend(&node->rot, &prev_kf->rot, &next_kf->rot, &prev_kf->rot_out,
                                    &next_kf->rot_in, blend_t);
            tex_ops_a_hermite_blend(&node->pos, &prev_kf->pos, &next_kf->pos, &prev_kf->pos_out,
                                    &next_kf->pos_in, blend_t);
        }
    }

    next_frame = (u16)(anim->frame_timer + 1);
    if ((u32)clip->frame_count < (u32)next_frame) {
        anim->frame_timer = 0;
    } else {
        anim->frame_timer = next_frame;
    }
}
