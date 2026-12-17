/* Model pose blending toward animation keyframes, dynamic vertex/OMD packet buffers, and bone red-marker vertex queries. */
#include "common.h"
#include "core/game.h"
#include "gfx/model_pose_marker.h"
#include "math/vu0.h"
#include <math.h>

static f32 gfx_clamp_step(f32 step, f32 min_step, f32 max_step) {
    if (step < min_step) {
        step = min_step;
    }
    if (max_step < step) {
        step = max_step;
    }
    return step;
}

static s32 gfx_is_pose_converged(const GfxPosePartNode *part, const GfxPoseAnimKeyframe *keyframe) {
    s32 axis;

    for (axis = 0; axis < 3; axis++) {
        f32 rot_diff = keyframe->rot[axis] - part->rot[axis];

        if (!((rot_diff > -0.001f) && (rot_diff < 0.001f))) {
            return 0;
        }
    }
    for (axis = 0; axis < 3; axis++) {
        f32 pos_diff = keyframe->pos[axis] - part->pos[axis];

        if (!((pos_diff > -1.0f) && (pos_diff < 1.0f))) {
            return 0;
        }
    }
    return 1;
}

static s32 gfx_blend_pose_impl(GfxPoseModelInstance *model, s32 slot, f32 blend_rate,
                               s32 clamp_rot, f32 min_rot_step, f32 max_rot_step) {
    s32 target_slot = slot & 0xFF;
    s32 done_count = 0;
    s32 part_count = (s32)model->part_count;
    GfxPoseAnimTrack *tracks = model->anim->tracks[target_slot];
    GfxPosePartNode *part_nodes = model->part_nodes;
    s32 part_idx;

    for (part_idx = 0; part_idx < part_count; part_idx++) {
        GfxPosePartNode *part = &part_nodes[part_idx];
        GfxPoseAnimKeyframe *keyframe = tracks[part_idx].keyframes;
        s32 axis;

        if ((part->skip_anim != 0) || (keyframe == NULL)) {
            done_count += 1;
            continue;
        }
        for (axis = 0; axis < 3; axis++) {
            f32 rot_delta = (keyframe->rot[axis] - part->rot[axis]) * blend_rate;

            if (clamp_rot != 0) {
                rot_delta = gfx_clamp_step(rot_delta, min_rot_step, max_rot_step);
            }
            part->rot[axis] += rot_delta;
        }
        part->rot[3] = keyframe->rot[3];
        for (axis = 0; axis < 3; axis++) {
            part->pos[axis] += (keyframe->pos[axis] - part->pos[axis]) * blend_rate;
        }
        part->pos[3] = keyframe->pos[3];
        if (gfx_is_pose_converged(part, keyframe) != 0) {
            done_count += 1;
        }
    }
    if (done_count < (s32)model->part_count) {
        return 0;
    }
    tex_ops_a_select_anim_slot(model, target_slot);
    return 1;
}

static u8 *gfx_align16_advance(u8 *cursor) {
    u32 unaligned = (u32)(u64)cursor & 0xF;

    if (unaligned != 0x10) {
        cursor += 0x10 - unaligned;
    }
    return cursor;
}

static s32 gfx_omd_strip_vert_count(const GfxPoseOmdStripHeader *strip) {
    return ((s32)(strip->tag_word & GFX_POSE_OMD_QWC_MASK) - 5) / 4;
}

static u8 *gfx_skip_omd_strips(u8 *pkt_cursor, s32 strip_count) {
    s32 strip_idx;

    for (strip_idx = 0; strip_idx < strip_count; strip_idx++) {
        GfxPoseOmdStripHeader *strip = (GfxPoseOmdStripHeader *)pkt_cursor;
        s32 vert_count = gfx_omd_strip_vert_count(strip);

        pkt_cursor += sizeof(GfxPoseOmdStripHeader) + (vert_count * sizeof(GfxPoseOmdVertex)) + 0x10;
    }
    return pkt_cursor;
}

static u16 gfx_resolve_omd_slot_index(const GfxPoseModelInstance *model, s32 mesh_idx) {
    if ((model->render_flags & GFX_POSE_FLAG_ANIM_ACTIVE) != 0) {
        return model->anim->tracks[model->anim->active_slot][mesh_idx].bone_id;
    }
    return (u16)mesh_idx;
}

static s32 gfx_resolve_def_index(const GfxPoseModelInstance *model, s32 part_idx, u16 *out_def_idx) {
    if ((model->render_flags & GFX_POSE_FLAG_ANIM_ACTIVE) != 0) {
        u16 mapped = model->anim->tracks[model->anim->active_slot][part_idx].bone_id;

        if (mapped == GFX_POSE_BONE_NONE) {
            return 0;
        }
        *out_def_idx = mapped;
        return 1;
    }
    *out_def_idx = (u16)part_idx;
    return 1;
}

static s32 gfx_is_strip_red_marker(const GfxPoseStripVertex *vert) {
    return (vert->color_r > 254.9f) && (vert->color_g < 0.1f) && (vert->color_b < 0.1f);
}

static s32 gfx_is_omd_red_marker(const GfxPoseOmdVertex *vert, s32 check_green) {
    if (check_green != 0) {
        return (vert->color[1] < 0.1f) && (vert->color[0] > 254.9f);
    }
    return vert->color[0] > 254.9f;
}

static s32 gfx_scan_strip_markers(GfxPoseModelInstance *model, s32 part_idx, u16 def_idx,
                                  f32 *out_pos, s32 skip_count, s32 count_only) {
    GfxPosePartDef *part_def = &model->part_defs[def_idx];
    u8 *strip_cursor = part_def->strips;
    s32 strip_idx;
    s32 marker_count = 0;

    for (strip_idx = 0; strip_idx < (s32)part_def->strip_count; strip_idx++) {
        GfxPoseStripHeader *strip_hdr = (GfxPoseStripHeader *)strip_cursor;
        GfxPoseStripVertex *verts = (GfxPoseStripVertex *)(strip_cursor + sizeof(GfxPoseStripHeader));
        s32 vert_count = (s32)strip_hdr->vert_count;
        s32 vert_idx;

        for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
            if (gfx_is_strip_red_marker(&verts[vert_idx]) != 0) {
                if (count_only != 0) {
                    marker_count += 1;
                } else if (skip_count == 0) {
                    Vector_ApplyMatrix(out_pos, model->part_nodes[part_idx].mat,
                                       &part_def->verts[verts[vert_idx].vert_index]);
                    return 1;
                } else {
                    skip_count -= 1;
                }
                break;
            }
        }
        strip_cursor = (u8 *)&verts[vert_count];
    }
    return marker_count;
}

static s32 gfx_scan_omd_markers(GfxPoseModelInstance *model, s32 part_idx, f32 *out_pos,
                                s32 skip_count, s32 count_only, s32 check_green, s32 apply_fallback) {
    s32 part_count = (s32)model->part_count;
    u8 *pkt_cursor = model->omd_packet_end;
    s32 mesh_idx;
    s32 marker_count = 0;

    for (mesh_idx = 0; mesh_idx < part_count; mesh_idx++) {
        u16 slot_idx = gfx_resolve_omd_slot_index(model, mesh_idx);
        s32 strip_count;
        s32 strip_idx;

        if (slot_idx == GFX_POSE_BONE_NONE) {
            continue;
        }
        pkt_cursor += 0x30;
        strip_count = (s32)model->omd_slots[slot_idx].strip_count;
        if (mesh_idx != part_idx) {
            pkt_cursor = gfx_skip_omd_strips(pkt_cursor, strip_count);
            continue;
        }
        for (strip_idx = 0; strip_idx < strip_count; strip_idx++) {
            GfxPoseOmdStripHeader *strip = (GfxPoseOmdStripHeader *)pkt_cursor;
            GfxPoseOmdVertex *verts = (GfxPoseOmdVertex *)(pkt_cursor + sizeof(GfxPoseOmdStripHeader));
            s32 vert_count = gfx_omd_strip_vert_count(strip);
            s32 vert_idx;

            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                if (gfx_is_omd_red_marker(&verts[vert_idx], check_green) != 0) {
                    if (count_only != 0) {
                        marker_count += 1;
                    } else if (skip_count == 0) {
                        Vector_Copy(out_pos, verts[vert_idx].pos);
                        Vector_ApplyMatrix(out_pos, model->part_nodes[part_idx].mat, out_pos);
                        return 1;
                    } else {
                        skip_count -= 1;
                    }
                    break;
                }
            }
            pkt_cursor = (u8 *)&verts[vert_count] + 0x10;
        }
    }
    if (apply_fallback != 0) {
        Vector_ApplyMatrix(out_pos, model->part_nodes[part_idx].mat, out_pos);
    }
    return marker_count;
}

s32 gfx_blend_pose_to_anim_slot(GfxPoseModelInstance *model, s32 slot, f32 blend_rate) {
    return gfx_blend_pose_impl(model, slot, blend_rate, 0, 0.0f, 0.0f);
}

s32 gfx_blend_pose_to_anim_slot_clamped(GfxPoseModelInstance *model, s32 slot, f32 blend_rate,
                                        f32 min_rot_step, f32 max_rot_step) {
    return gfx_blend_pose_impl(model, slot, blend_rate, 1, min_rot_step, max_rot_step);
}

u8 *gfx_copy_part_work_verts(u8 *dst_buf, GfxPoseModelInstance *model) {
    Uint128 *dst_qw = (Uint128 *)gfx_align16_advance(dst_buf);
    s32 part_count = (s32)model->part_count;
    s32 part_idx;

    for (part_idx = 0; part_idx < part_count; part_idx++) {
        GfxPosePartDef *part_def = &model->part_defs[part_idx];
        s32 vert_count = (s32)part_def->vert_count;

        model->part_nodes[part_idx].work_verts = (GfxPoseVec4 *)dst_qw;
        if (vert_count != 0) {
            Uint128 *src_qw = (Uint128 *)part_def->verts;
            s32 vert_idx;

            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                dst_qw[vert_idx] = src_qw[vert_idx];
            }
            dst_qw += vert_count;
        }
    }
    return (u8 *)dst_qw;
}

u8 *gfx_clone_omd_packet(u8 *dst_buf, GfxPoseModelInstance *model) {
    u8 *aligned_dst = gfx_align16_advance(dst_buf);
    u8 *src_start = model->omd_packet_end;
    u8 *src_cursor = src_start;
    s32 mesh_count = (s32)model->mesh_count;
    s32 mesh_idx;
    s32 byte_size;

    model->alt_packet_end = aligned_dst;
    for (mesh_idx = 0; mesh_idx < mesh_count; mesh_idx++) {
        s32 strip_count = (s32)model->omd_slots[mesh_idx].strip_count;

        src_cursor += 0x30;
        src_cursor = gfx_skip_omd_strips(src_cursor, strip_count);
    }
    byte_size = (s32)(src_cursor - src_start) + 0x10;
    Memory_CopyWords(model->alt_packet_end, src_start, byte_size / 4);
    return aligned_dst + byte_size;
}

void gfx_wave_part_verts_y(GfxPoseModelInstance *model, s32 part_idx) {
    GfxPosePartDef *part_def = &model->part_defs[part_idx];
    GfxPoseVec4 *work_verts = model->part_nodes[part_idx].work_verts;
    GfxPoseVec4 *dst_verts = part_def->verts;
    s32 vert_idx;

    for (vert_idx = 0; vert_idx < (s32)part_def->vert_count; vert_idx++) {
        switch (vert_idx) {
        case 0:
        case 1:
        case 5:
        case 7:
            dst_verts[vert_idx].vec[1] =
                (work_verts[vert_idx].vec[1] + 32.0f) +
                (sinf((f32)(game_frame_counter % 314U) * 0.1f) * 32.0f);
            break;
        default:
            break;
        }
    }
}

void gfx_find_bone_marker_pos(GfxPoseModelInstance *model, s32 bone_id, f32 *out_pos) {
    s32 part_idx = gfx_find_anim_part_index(model, bone_id);
    u16 def_idx = 0;

    if (gfx_resolve_def_index(model, part_idx, &def_idx) == 0) {
        return;
    }
    if ((model->render_flags & GFX_POSE_FLAG_OMD_PACKET) == 0) {
        gfx_scan_strip_markers(model, part_idx, def_idx, out_pos, 0, 0);
        return;
    }
    gfx_scan_omd_markers(model, part_idx, out_pos, 0, 0, 0, 1);
}

void gfx_find_nth_bone_marker_pos(GfxPoseModelInstance *model, s32 bone_id, f32 *out_pos, s32 skip_count) {
    s32 part_idx = gfx_find_anim_part_index(model, bone_id);
    u16 def_idx = 0;

    if (gfx_resolve_def_index(model, part_idx, &def_idx) == 0) {
        return;
    }
    if ((model->render_flags & GFX_POSE_FLAG_OMD_PACKET) == 0) {
        gfx_scan_strip_markers(model, part_idx, def_idx, out_pos, skip_count, 0);
        return;
    }
    gfx_scan_omd_markers(model, part_idx, out_pos, skip_count, 0, 1, 0);
}

s32 gfx_count_bone_markers(GfxPoseModelInstance *model, s32 bone_id) {
    s32 part_idx = gfx_find_anim_part_index(model, bone_id);
    u16 def_idx = 0;

    if (gfx_resolve_def_index(model, part_idx, &def_idx) == 0) {
        return 0;
    }
    if ((model->render_flags & GFX_POSE_FLAG_OP2_REMAP) != 0) {
        return gfx_scan_strip_markers(model, part_idx, def_idx, NULL, 0, 1);
    }
    return gfx_scan_omd_markers(model, part_idx, NULL, 0, 1, 1, 0);
}
